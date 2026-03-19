import * as THREE from "three";
import { PgmInfo } from "../mesh/MapMesh";
import PF from "pathfinding";
import { mergeGeometries } from "three/examples/jsm/utils/BufferGeometryUtils.js";
import { BaseMesh } from "./MeshUtils";
import { world2grid } from "./PathUtils";

/**
 * 创建坐标系文字标签
 * @param text
 * @param color
 */
export const makeAxisLabel = (text: string, color: string): THREE.Sprite => {
  const canvas = document.createElement("canvas");
  const ctx = canvas.getContext("2d");
  canvas.width = 64;
  canvas.height = 64;
  if (ctx) {
    ctx.fillStyle = color;
    ctx.font = "bold 48px Arial";
    ctx.textAlign = "center";
    ctx.textBaseline = "middle";
    ctx.fillText(text, 32, 32);
  }

  const texture = new THREE.CanvasTexture(canvas);
  const mat = new THREE.SpriteMaterial({ map: texture, depthTest: false });
  const sprite = new THREE.Sprite(mat);
  sprite.scale.set(1, 1, 1); // 可调大小
  return sprite;
};

/* ---------- PGM -> PNG -> Three ---------- */
export const p5ToPNG = (pgmInfo: PgmInfo): string => {
  const canvas = document.createElement("canvas");
  canvas.width = pgmInfo.width;
  canvas.height = pgmInfo.height;
  const ctx = canvas.getContext("2d");
  if (ctx) {
    const img = ctx.createImageData(pgmInfo.width, pgmInfo.height);
    for (let i = 0; i < pgmInfo.data.length; i++) {
      const v = Math.round(pgmInfo.data[i] * 255);
      img.data[i * 4] = img.data[i * 4 + 1] = img.data[i * 4 + 2] = v;
      img.data[i * 4 + 3] = 255;
    }
    ctx.putImageData(img, 0, 0);
  }
  return canvas.toDataURL("image/png");
};

const UN_WALKABLE_THRESHOLD = 0.8;
/**
 * 构建导航网格
 * @param pgmInfo
 */
export const buildNavGrid = ({ width, height, data }: PgmInfo): PF.Grid => {
  const matrix = [];
  for (let y = 0; y < height; y++) {
    const row = [];
    for (let x = 0; x < width; x++) {
      row.push(data[y * width + x] < UN_WALKABLE_THRESHOLD ? 1 : 0); //小于0.8都视为不可通行,PF.Grid中0 or false 表示可通行
    }
    matrix.push(row);
  }
  return new PF.Grid(matrix);
};

/* ---------- 生成 Three 地面 ---------- */

interface Options {
  groundMaterialType?: number; // 0:纯色; 1:贴图
  groundColor?: THREE.ColorRepresentation; // 地面颜色
  groundTexture?: string; // 地面贴图URL
  groundTextureRepeat?: { x: number; y: number }; // 地面纹理平铺间隔（世界单位）
  wallMaterialType?: number; // 0:纯色; 1:贴图
  wallColor?: THREE.ColorRepresentation; // 墙体颜色
  wallTexture?: string; // 墙体贴图URL
  wallTextureRepeat?: { x: number; y: number }; // 墙体纹理平铺间隔（世界单位）
}

/**
 * 构建墙体和体面
 * @param pgm
 * @param wallHeight
 * @param options
 */
export const buildOptionsGround = (
  pgm: PgmInfo,
  wallHeight: number,
  options: Options
): THREE.Group => {
  const group = new THREE.Group();
  group.name = "ground";
  const { width, height, data, scale } = pgm;

  /* 1. 地面 - 手动UV贴图 */
  const groundGeo = new THREE.PlaneGeometry(width * scale, height * scale);
  groundGeo.rotateX(-Math.PI / 2);

  let groundMat: THREE.MeshStandardMaterial;
  const shouldUseGroundTexture =
    options.groundMaterialType === 1 && !!options.groundTexture;

  if (shouldUseGroundTexture) {
    // 重新计算UV坐标
    const pos = groundGeo.attributes.position;
    const uv = new Float32Array(pos.count * 2);
    const repeatX = options.groundTextureRepeat?.x ?? 10.0; // 默认每10单位重复
    const repeatY = options.groundTextureRepeat?.y ?? 10.0;

    for (let i = 0; i < pos.count; i++) {
      const x = pos.getX(i);
      const z = pos.getZ(i);
      uv[i * 2] = x / repeatX; // U坐标
      uv[i * 2 + 1] = z / repeatY; // V坐标
    }

    groundGeo.setAttribute("uv", new THREE.BufferAttribute(uv, 2));

    const tex = new THREE.TextureLoader().load(options.groundTexture!);
    tex.wrapS = tex.wrapT = THREE.RepeatWrapping;
    tex.repeat.set(1, 1); // UV已包含重复信息，这里设为1

    groundMat = new THREE.MeshStandardMaterial({
      map: tex,
      roughness: 0.8,
      metalness: 0.2,
      side: THREE.DoubleSide,
    });
  } else {
    groundMat = new THREE.MeshStandardMaterial({
      color: options.groundColor || 0xeeeeee,
      roughness: 0.8,
      metalness: 0.2,
      side: THREE.DoubleSide,
    });
  }

  group.add(new THREE.Mesh(groundGeo, groundMat));

  /* 2. 墙体几何体收集 */
  const boxGeo = new THREE.BoxGeometry(scale, wallHeight, scale);
  const geometries: THREE.BufferGeometry[] = [];
  const dummy = new THREE.Object3D();

  for (let x = 0; x < width; x++) {
    let y = 0;
    while (y < height) {
      if (data[y * width + x] === 0) {
        const yStart = y;
        while (y < height && data[y * width + x] === 0) y++;
        const h = y - yStart;
        dummy.position.set(
          (x - width / 2 + 0.5) * scale,
          wallHeight / 2,
          (yStart + h / 2 - height / 2) * scale
        );
        dummy.scale.set(1, 1, h);
        dummy.updateMatrix();
        const geo = boxGeo.clone();
        geo.applyMatrix4(dummy.matrix);
        geometries.push(geo);
      } else {
        y++;
      }
    }
  }

  /* 3. 墙体材质与网格 */
  if (geometries.length) {
    const mergedGeo = mergeGeometries(geometries, false);
    let wallMat: THREE.MeshStandardMaterial;
    const shouldUseWallTexture =
      options.wallMaterialType === 1 && !!options.wallTexture;

    if (shouldUseWallTexture) {
      const pos = mergedGeo.attributes.position;
      const normal = mergedGeo.attributes.normal;
      const uv = new Float32Array(pos.count * 2);
      const repeatX = options.wallTextureRepeat?.x ?? 1.0;
      const repeatY = options.wallTextureRepeat?.y ?? 1.0;

      for (let i = 0; i < pos.count; i++) {
        const x = pos.getX(i);
        const y = pos.getY(i);
        const z = pos.getZ(i);
        const nx = normal.getX(i);
        const ny = normal.getY(i);
        const nz = normal.getZ(i);

        if (Math.abs(ny) > 0.9) {
          // 顶面/底面
          uv[i * 2] = x / repeatX;
          uv[i * 2 + 1] = z / repeatY;
        } else if (Math.abs(nx) > 0.9) {
          // 左/右面
          uv[i * 2] = z / repeatX;
          uv[i * 2 + 1] = y / repeatY;
        } else if (Math.abs(nz) > 0.9) {
          // 前/后面
          uv[i * 2] = x / repeatX;
          uv[i * 2 + 1] = y / repeatY;
        }
      }

      mergedGeo.setAttribute("uv", new THREE.BufferAttribute(uv, 2));

      const loader = new THREE.TextureLoader();
      const wallTexture = loader.load(options.wallTexture!);
      wallTexture.wrapS = wallTexture.wrapT = THREE.RepeatWrapping;
      wallTexture.repeat.set(1, 1);

      wallMat = new THREE.MeshStandardMaterial({
        map: wallTexture,
        roughness: 0.9,
        metalness: 0.1,
      });
    } else {
      wallMat = new THREE.MeshStandardMaterial({
        color: options.wallColor,
        roughness: 0.9,
        metalness: 0.1,
      });
    }

    group.add(new THREE.Mesh(mergedGeo, wallMat));
  }

  return group;
};

/* 获取点A(xA,yA) 绕点B旋转后的坐标 */
function rotateAround(
  xA: number,
  yA: number,
  xB: number,
  yB: number,
  deg: number
): { x: number; y: number } {
  const rad = (deg * Math.PI) / 180;
  const cos = Math.cos(rad);
  const sin = Math.sin(rad);
  const dx = xA - xB;
  const dy = yA - yB;
  return {
    x: Math.round(xB + dx * cos - dy * sin),
    y: Math.round(yB + dx * sin + dy * cos),
  };
}

/**
 * 把一组静态物体当作障碍写进导航网格
 * @param navGrid  PF.Grid 对象（会被就地修改）
 * @param pgmInfo  地图元数据
 * @param meshes   通过 loadStaticMesh 得到的物体列表
 */
export const markStaticObstacles = (
  navGrid: PF.Grid,
  pgmInfo: PgmInfo,
  meshes: BaseMesh[]
): void => {
  const { scale, width, height } = pgmInfo;

  meshes.forEach((mesh) => {
    // 1. 中心点 → 栅格
    const { gx: cx, gy: cy } = world2grid(mesh.x, mesh.z, pgmInfo);

    // 2. 计算物体在栅格里的半宽/半高（单位：格）
    //    如果 mesh 没有 width/depth 就用默认值 0.5 m
    const halfWidthG = Math.ceil((mesh.width ?? 0.5) / scale / 2);
    const halfDepthG = Math.ceil((mesh.height ?? 0.5) / scale / 2);

    // 3. 遍历矩形区域
    const x0 = Math.max(0, cx - halfWidthG);
    const x1 = Math.min(width - 1, cx + halfWidthG);
    const y0 = Math.max(0, cy - halfDepthG);
    const y1 = Math.min(height - 1, cy + halfDepthG);
    for (let gy = y0; gy <= y1; gy++) {
      for (let gx = x0; gx <= x1; gx++) {
        const { x, y } = rotateAround(gx, gy, cx, cy, mesh.angle ?? 0);
        navGrid.setWalkableAt(x, y, false);
      }
    }
  });
};
