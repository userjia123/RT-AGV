import * as THREE from "three";
import * as TWEEN from "@tweenjs/tween.js";
import { GLTFLoader } from "three/examples/jsm/loaders/GLTFLoader.js";
import { IPoint } from "../SceneSolution";

const modelCache = new Map<string, THREE.Group>();

interface VehicleOpts {
  id: string | number;
  startPosition: THREE.Vector3;
  scene: THREE.Scene;
  modelUrl: string;
  linearSpeed?: number;
  angularSpeed?: number;
  tweenGroup?: TWEEN.Group;
}

interface MoveOpts {
  linearSpeed?: number;
  angularSpeed?: number;
  delay?: number;
}
const obstacle_avoidance = false; //是否避障
export class Vehicle {
  public readonly id: string | number;
  public readonly scene: THREE.Scene;
  public readonly linearSpeed: number;
  public readonly angularSpeed: number;

  public path: IPoint[] = [];
  public isMoving = false;
  public tweens: TWEEN.Group;

  private _paused = false;
  private _modelUrl: string;
  private _startPosition: THREE.Vector3;
  private _loadPromise: Promise<void> | null = null;
  private model: THREE.Group | null = null;
  private CAR_SIZE = new THREE.Vector3();
  private static readonly _UP = new THREE.Vector3(0, 1, 0);

  constructor(opts: VehicleOpts) {
    this.id = opts.id;
    this.scene = opts.scene;
    this.linearSpeed = opts.linearSpeed ?? 0.5;
    this.angularSpeed = opts.angularSpeed ?? 0.1;
    this.tweens = opts.tweenGroup ?? new TWEEN.Group();
    this._modelUrl = opts.modelUrl;
    this._startPosition = opts.startPosition.clone();

    this._loadModelDeferred().then(() => {
      if (this.model) {
        VehicleManager.get().updateBox(this.id, this.model);
      }
    });
  }

  public async ready(): Promise<void> {
    if (!this._loadPromise) {
      await this._loadModelDeferred();
    }
    return this._loadPromise!;
  }

  /**
   * 更新小车初始位置
   * @param position
   */
  public updateStartPosition(position: THREE.Vector3) {
    this._startPosition = position.clone();
    if (this.model) {
      this.model.position.copy(position);
    }
  }

  /**
   * 获取小车当前位置
   */
  public getCurrentPosition(): THREE.Vector3 {
    if (!this.model) {
      return this._startPosition.clone();
    }
    return this.model.position.clone();
  }

  /**
   * 设置小车移动路径
   * @param movePath
   */
  public setPath(movePath: IPoint[] = []): void {
    this.path = movePath.slice();
  }

  /**
   * 追加路径并移动
   * @param points
   * @param opts
   */
  public async appendPathAndMove(
    points: IPoint[],
    opts: MoveOpts
  ): Promise<void> {
    this.path.push(...points);
    await this.moveAlongPath(opts);
  }

  /**
   * 沿路径移动
   * @param opts
   */
  public async moveAlongPath(opts: MoveOpts): Promise<void> {
    // 防止重复启动
    if (this.isMoving) return;
    await this.ready();

    // 如果路径为空，直接返回
    if (this.path.length === 0) return;

    this.isMoving = true;
    this._paused = false;
    const linearSpeed = opts.linearSpeed || this.linearSpeed;
    const delayMs = (opts.delay ?? 0) * 1000;

    await new Promise((res) => setTimeout(res, delayMs));

    try {
      // 使用 while 循环 + shift() 消费路径
      while (this.isMoving && this.path.length > 0) {
        // 处理暂停：轮询等待恢复
        if (this._paused) {
          await new Promise((resolve) => {
            const checkInterval = setInterval(() => {
              if (!this._paused || !this.isMoving) {
                clearInterval(checkInterval);
                resolve(null);
              }
            }, 50);
          });
          continue; // 回到循环开头再次检查状态
        }

        // 取出下一个点并从路径中移除
        const pt = this.path.shift()!;
        await this._moveTo(pt, linearSpeed);
      }
    } finally {
      // 确保状态清理：完成后或调用 stop() 中断后清空路径
      this.isMoving = false;
      this.path = []; // 重要：清空残留路径
    }
  }

  /**
   * 暂停
   */
  public pause(): void {
    this._paused = true;
  }

  /**
   * 取消暂停
   */
  public resume(): void {
    this._paused = false;
  }

  /**
   * 停止
   */
  public stop(): void {
    this.isMoving = false;
    this.path = [];
    if (this._frameId) {
      cancelAnimationFrame(this._frameId);
      this._frameId = null;
    }
    this._removeAllTweens();
  }

  public destroy(): void {
    this.stop();
    if (this.model) {
      this.scene.remove(this.model);
      VehicleManager.get().removeBox(this.id);
      this.model = null;
    }
  }

  private _loadModelDeferred(): Promise<void> {
    if (!this._loadPromise) {
      this._loadPromise = this._loadModel(this._modelUrl).then((template) => {
        this.model = template.clone();
        this.model.position.copy(this._startPosition);
        this.scene.add(this.model);
      });
    }
    return this._loadPromise;
  }

  private async _loadModel(url: string): Promise<THREE.Group> {
    if (modelCache.has(url)) {
      return modelCache.get(url)!;
    }

    const gltf = await new GLTFLoader().loadAsync(url);
    const box = new THREE.Box3().setFromObject(gltf.scene);
    box.getSize(this.CAR_SIZE);

    const padding = 0.2;
    this.CAR_SIZE.addScalar(padding);

    const scene = gltf.scene as THREE.Group;
    modelCache.set(url, scene);
    return scene;
  }

  private _frameId: number | null = null;
  private _moveTo({ x, z, stay = 0 }: IPoint, speed: number): Promise<void> {
    return new Promise((resolve) => {
      if (!this.model) {
        resolve();
        return;
      }

      const startPos = this.model.position.clone();
      const endPos = new THREE.Vector3(x, startPos.y, z);
      const dir = new THREE.Vector3().subVectors(endPos, startPos).normalize();
      const totalLen = startPos.distanceTo(endPos);

      let walked = 0;
      let lastTime = performance.now();

      // 先转向目标
      const targetYaw = Math.atan2(dir.x, dir.z);
      const euler = new THREE.Euler().setFromQuaternion(
        this.model.quaternion,
        "YXZ"
      );
      const currentYaw = euler.y;
      const fixedYaw = currentYaw + unwrapRad(targetYaw - currentYaw);

      new TWEEN.Tween({ yaw: currentYaw }, this.tweens)
        .to({ yaw: fixedYaw }, 500)
        .onUpdate((o) => {
          this.model!.quaternion.setFromAxisAngle(Vehicle._UP, o.yaw);
        })
        .start();

      const step = (currentTime: number) => {
        // 停止条件检查
        if (!this.model || !this.isMoving) {
          resolve();
          return;
        }

        // 暂停处理：重置时间戳，避免恢复后瞬移
        if (this._paused) {
          lastTime = currentTime;
          this._frameId = requestAnimationFrame(step);
          return;
        }

        // 计算实际增量时间（秒）
        const deltaTime = (currentTime - lastTime) / 1000;
        lastTime = currentTime;

        // 到达终点
        const remain = totalLen - walked;
        if (remain <= 0) {
          VehicleManager.get().updateBox(this.id, this.model);
          setTimeout(resolve, stay * 1000);
          return;
        }

        // 计算目标位置
        const wantDist = speed * deltaTime;
        const actualDist = Math.min(wantDist, remain);
        const nextPos = startPos
          .clone()
          .add(dir.clone().multiplyScalar(walked + actualDist));

        // 碰撞检测：失败则退避等待 100ms
        if (
          obstacle_avoidance &&
          !VehicleManager.get().canMove(this.id, nextPos, this.CAR_SIZE)
        ) {
          setTimeout(() => {
            this._frameId = requestAnimationFrame(step);
          }, 100);
          return;
        }

        // 安全移动
        this.model.position.copy(nextPos);
        walked += actualDist;
        VehicleManager.get().updateBox(this.id, this.model);

        this._frameId = requestAnimationFrame(step);
      };

      this._frameId = requestAnimationFrame(step);
    });
  }

  private _removeAllTweens(): void {
    this.tweens.removeAll();
  }
}

function unwrapRad(delta: number): number {
  return (
    ((((delta + Math.PI) % (2 * Math.PI)) + 2 * Math.PI) % (2 * Math.PI)) -
    Math.PI
  );
}

export class VehicleManager {
  private static _ins: VehicleManager;

  static get(): VehicleManager {
    if (!this._ins) {
      this._ins = new VehicleManager();
    }
    return this._ins;
  }

  private boxes = new Map<string, THREE.Box3>();

  updateBox(id: string | number, obj: THREE.Object3D): void {
    const box = new THREE.Box3().setFromObject(obj);
    this.boxes.set(String(id), box);
  }

  removeBox(id: string | number): void {
    this.boxes.delete(String(id));
  }

  /**
   * 判断是否碰撞
   * @param selfID
   * @param nextPos
   * @param size
   */
  canMove(
    selfID: string | number,
    nextPos: THREE.Vector3,
    size: THREE.Vector3
  ): boolean {
    const selfBox = new THREE.Box3().setFromCenterAndSize(nextPos, size);

    for (const [id, box] of this.boxes) {
      if (id === String(selfID)) continue; // 跳过自身
      if (selfBox.intersectsBox(box)) return false;
    }
    return true;
  }
}
