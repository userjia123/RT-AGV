import * as THREE from "three";
import { PMREMGenerator } from "three";
import { HDRLoader } from "three/examples/jsm/loaders/HDRLoader";
import { OrbitControls } from "three/examples/jsm/controls/OrbitControls.js";
import { WebGLRenderer } from "three/src/renderers/WebGLRenderer.js";
import {
  makeAxisLabel,
  buildNavGrid,
  buildOptionsGround,
  markStaticObstacles,
} from "./utils/threeUtils";
import { MapMesh, PgmInfo } from "./mesh/MapMesh";
import PF from "pathfinding";
import {
  BaseMesh,
  makeLabel,
  makeModel,
  makePathObject,
  makePoint,
  makeShelf,
  makeWaitingArea,
  makeWall,
} from "./utils/MeshUtils";
import { Vehicle } from "./dynamicModel/vehicle";
import { getPathLength } from "./utils/PathUtils";
import { Result } from "./module/Result";
import { PathWorkerAgent } from "./worker/PathWorkerAgent";

interface SceneOpts {
  container?: HTMLDivElement | null; //场景容器
  axesHelper?: boolean; //显示世界坐标系
  createNavGrid2D?: boolean; //是否创建导航网格
  hdrTexture?: string; //天空盒
}

interface mapOptions {
  groundMaterialType?: number; //地面材质类型 0:纯色;1:贴图;
  groundColor?: THREE.ColorRepresentation; //地面颜色
  groundTexture?: string; //地面材质贴图
  groundTextureRepeat?: { x: number; y: number }; // 地面纹理平铺间隔（世界单位）,默认1
  wallMaterialType?: number; //墙体材质类型，0:纯色;1:贴图;
  wallColor?: THREE.ColorRepresentation; //墙体颜色
  wallTexture?: string; //墙体材质贴图
  wallTextureRepeat?: { x: number; y: number }; // 墙体纹理平铺间隔（世界单位），默认1
}

export class SceneSolution {
  public container: HTMLDivElement | null;
  public width: number;
  public height: number;
  public scene: THREE.Scene;
  public camera: THREE.PerspectiveCamera;
  public renderer: WebGLRenderer;
  public axesHelper?: boolean;
  public controls: OrbitControls;
  private pgmInfo!: PgmInfo;
  private navGrid2D!: PF.Grid;

  private staticGroup!: THREE.Group;
  private pathGroup!: THREE.Group;
  private labelGroup!: THREE.Group;
  private pointGroup!: THREE.Group;
  private shelfGroup!: THREE.Group;
  private wallGroup!: THREE.Group;
  private waitingAreaGroup!: THREE.Group;
  private palletGroup!: THREE.Group;
  private modelGroup!: THREE.Group;

  private vehicleNameMap = new Map<string, Vehicle>();
  private vehicleMap = new Map<string, Array<Vehicle>>();

  private worker = new PathWorkerAgent();

  constructor(opts: SceneOpts = {}) {
    this.container =
      opts.container ??
      (document.getElementById("sceneSolution") as HTMLDivElement | null);
    this.axesHelper = opts.axesHelper ?? true;

    this.width = this.container ? this.container.clientWidth : 800;
    this.height = this.container ? this.container.clientHeight : 600;

    //初始化场景
    this.scene = new THREE.Scene();
    //this.scene.background = new THREE.Color(0xf0f0f0);
    const aspect = this.width / this.height;
    this.camera = new THREE.PerspectiveCamera(45, aspect, 0.1, 1000);
    this.camera.position.set(20, 20, 20);
    this.renderer = new THREE.WebGLRenderer({ antialias: true });
    //this.renderer.outputEncoding = THREE.sRGBEncoding;
    this.renderer.setSize(this.width, this.height);
    this.container?.appendChild(this.renderer.domElement);

    // 2. 加载 HDR 并生成环境贴图
    const pmrem = new PMREMGenerator(this.renderer);
    pmrem.compileEquirectangularShader();
    new HDRLoader()
      .setDataType(THREE.FloatType)
      .load(opts.hdrTexture || "/hdr/9.hdr", (texture) => {
        const envMap = pmrem.fromEquirectangular(texture).texture;
        this.scene.environment = envMap;
        this.scene.background = envMap;
        texture.dispose();
        pmrem.dispose();
      });

    if (this.axesHelper) {
      this.addAxesHelper();
    }

    this.controls = new OrbitControls(this.camera, this.renderer.domElement);
    this.controls.enableDamping = true;
    this.controls.maxPolarAngle = Math.PI / 2 - 0.15; // 0.05 弧度 ≈ 3° 余量
    this.controls.maxDistance = 200;
    this.controls.minDistance = 2;

    this.staticGroup = new THREE.Group();
    this.scene.add(this.staticGroup);
    this.pathGroup = new THREE.Group();
    this.scene.add(this.pathGroup);
    this.initOther();

    this.animate();
  }
  private animate(): void {
    requestAnimationFrame(() => this.animate());
    this.vehicleMap.forEach((vehicleList) => {
      vehicleList.forEach((vehicle) => {
        vehicle.tweens.update();
      });
    });
    this.vehicleNameMap.forEach((vehicle) => {
      vehicle.tweens.update();
    });
    this.controls.update();
    this.renderer.render(this.scene, this.camera);
  }

  private initOther(): void {
    this.labelGroup = new THREE.Group();
    this.labelGroup.name = "labelGroup";

    this.pointGroup = new THREE.Group();
    this.pointGroup.name = "pointGroup";

    this.shelfGroup = new THREE.Group();
    this.shelfGroup.name = "shelfGroup";

    this.wallGroup = new THREE.Group();
    this.wallGroup.name = "wallGroup";

    this.waitingAreaGroup = new THREE.Group();
    this.waitingAreaGroup.name = "waitingAreaGroup";

    this.palletGroup = new THREE.Group();
    this.palletGroup.name = "palletGroup";

    this.modelGroup = new THREE.Group();
    this.modelGroup.name = "modelGroup";
  }

  public onWindowResize(): void {
    if (!this.container) return;

    // 更新容器尺寸
    this.width = this.container.clientWidth;
    this.height = this.container.clientHeight;

    // 更新相机
    this.camera.aspect = this.width / this.height;
    this.camera.updateProjectionMatrix();

    // 更新渲染器
    this.renderer.setSize(this.width, this.height);
  }

  /**
   * 添加世界坐标系
   * @private
   */
  private addAxesHelper(): void {
    // 1. 箭头部分
    const axes = new THREE.AxesHelper(5); // 5 单位长度
    axes.position.y = 0.01;
    this.scene.add(axes);
    // 3. 把标签放到箭头顶端
    const labelX = makeAxisLabel("X", "#ff0000");
    const labelY = makeAxisLabel("Y", "#00ff00");
    const labelZ = makeAxisLabel("Z", "#0000ff");
    labelX.position.set(5.2, 0, 0);
    labelY.position.set(0, 5.2, 0);
    labelZ.position.set(0, 0, 5.2);
    this.scene.add(labelX, labelY, labelZ);
  }

  /**
   * 加载地图
   * @param buffer
   * @param opts
   */
  public loadMap(buffer: ArrayBuffer, opts: mapOptions): void {
    MapMesh.create(buffer).then((mapMesh) => {
      this.pgmInfo = mapMesh.pgmInfo;
      this.navGrid2D = buildNavGrid(mapMesh.pgmInfo);
      // 1. 清旧
      const old = this.scene.getObjectByName("ground");
      if (old) this.scene.remove(old);
      const group = buildOptionsGround(mapMesh.pgmInfo, 2, opts);
      this.scene.add(group);
    });
  }

  /**
   * 加载静态模型
   * @param type 元素类型:label、point、wall、shelf、waiting、model
   * @param elementList
   */
  public async loadStaticElements(
    type: string,
    elementList: BaseMesh[]
  ): Promise<void> {
    const group = new THREE.Group();
    group.name = type;
    const navMeshList = new Array<BaseMesh>();
    for (const element of elementList) {
      switch (type) {
        case "label":
          group.add(makeLabel(element));
          break;
        case "point":
          group.add(makePoint(element));
          break;
        case "wall": {
          group.add(await makeWall(element));
          navMeshList.push(element);
          break;
        }
        case "shelf": {
          group.add(await makeShelf(element));
          navMeshList.push(element);
          break;
        }
        case "waiting":
          group.add(makeWaitingArea(element));
          break;
        case "model": {
          const model = await makeModel(element);
          this.modelGroup.add(model);

          const box = new THREE.Box3().setFromObject(model);
          const size = new THREE.Vector3();
          box.getSize(size);
          element.width = size.x;
          element.height = size.z;
          element.depth = size.y;
          navMeshList.push(element);
          break;
        }
      }
    }
    this.scene.add(group);
    markStaticObstacles(this.navGrid2D, this.pgmInfo, navMeshList);
  }

  /**
   * 加载小车，后再设置路径
   * @param name
   * @param modelUrl
   * @param position
   */
  public async addOrUpdateVehicle(vehicleInfo: IVehicleInfo): Promise<Result> {
    console.log(vehicleInfo);
    const errors: string[] = [];

    const { name, initPose, modelUrl, linearSpeed } = vehicleInfo;
    if (!name) {
      return Result.fail("名称不能为空");
    }
    if (!modelUrl) {
      return Result.fail("模型地址不能为空");
    }

    const vehicle = this.vehicleNameMap.get(name);
    if (vehicle) {
      vehicle.updateStartPosition(new THREE.Vector3(initPose.x, 0, initPose.z));
    } else {
      const newVehicle = new Vehicle({
        id: name,
        startPosition: new THREE.Vector3(initPose.x, 0, initPose.z),
        scene: this.scene,
        modelUrl: modelUrl,
        linearSpeed: linearSpeed,
      });

      this.vehicleNameMap.set(name, newVehicle);
    }

    return Result.ok("加载成功", errors);
  }

  /**
   * 规划路径
   * @param pathList 航点
   * @param radius 膨胀半径
   */
  public async planPath(
    pathList: Array<IPoint>,
    radius: number
  ): Promise<IPath> {
    const route = await this.worker.planPath(
      pathList,
      radius,
      this.pgmInfo,
      this.navGrid2D
    );
    const routeLength = getPathLength(route);
    return { route, routeLength };
  }

  /**
   * 规划路径并移动
   * @param name
   * @param pathList
   * @param radius
   */
  public async planPathAndMove(
    name: string,
    pathList: Array<IPoint>,
    radius: number
  ): Promise<void> {
    const vehicle = this.vehicleNameMap.get(name);
    if (!vehicle) return Promise.reject(`未找到该小车:${name}`);
    const startPosition = vehicle.getCurrentPosition();
    const wayPoint = [
      { x: startPosition.x, y: startPosition.y, z: startPosition.z, stay: 0 },
      ...pathList,
    ];
    const route = await this.worker.planPath(
      wayPoint,
      radius,
      this.pgmInfo,
      this.navGrid2D
    );
    await this.drawPath(name, route);
    await vehicle.appendPathAndMove(route, {});
    return Promise.resolve();
  }

  /**
   * 绘制路径
   * @param name
   * @param path
   * @param color
   * @private
   */
  private async drawPath(
    name: string,
    path: Array<IPoint>,
    color?: number
  ): Promise<void> {
    const oldPath = this.pathGroup.getObjectByName(name);
    if (oldPath) {
      this.pathGroup.remove(oldPath);
    }
    const pathObject = await makePathObject(name, path, color);
    this.pathGroup.add(pathObject);
  }

  /**
   * 移动小车
   */
  public async startMove(): Promise<void> {
    const allVehicles = [...this.vehicleMap.values()].flat();
    let delay = 0;
    await Promise.all(
      allVehicles.map((vehicle) =>
        vehicle.moveAlongPath({
          delay: (delay += 2) - 2,
        })
      )
    );
  }

  private getWayPoints(startPosition: IPoint, path: Array<IPoint>, times = 1) {
    if (!startPosition || !path || path.length == 0) return [];

    const cyclePoints = path.map((item) => {
      return { x: Number(item.x), z: Number(item.z), stay: Number(item.stay) };
    });

    const wayPoints = [startPosition];
    for (let i = 0; i < times; i++) {
      wayPoints.push(...cyclePoints);
    }
    wayPoints.push(startPosition);
    return wayPoints;
  }
}

interface IVehicleInfo {
  name: string;
  modelUrl: string;
  linearSpeed?: number;
  initPose: IPoint;
}

export interface IPoint {
  id?: string | number;
  x: number;
  y?: number;
  z: number;
  stay: number;
}

export interface IVehicleType {
  id?: string | number | null;
  name: string;
  modelUrl: string;
  width: number;
  height: number;
  depth: number;
  minSpeed?: number;
  maxSpeed?: number;
  agvDetailList: Array<IVehicle> | null;
}

interface IVehicle {
  id?: string | number | null;
  name?: string;
  linearSpeed: number;
  initPose: IPoint;
  pathList: Array<IPoint>;
  routeLength: number;
  modelUrl?: string;
}

interface IPath {
  route: Array<IPoint>;
  routeLength: number;
}
