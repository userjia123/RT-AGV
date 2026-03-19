import { PgmInfo } from "../mesh/MapMesh";
import { IPoint } from "../SceneSolution";
import PF from "pathfinding";
import * as THREE from "three";

/*  路段缓存  */
const pathCache = new Map<string, IPoint[]>();
/*  膨胀地图缓存  */
const inflatedGridCache = new Map<string, PF.Grid>();
function gridKey(radius: number, pgmInfo: PgmInfo): string {
  return `${pgmInfo.width}-${pgmInfo.height}-${pgmInfo.scale.toFixed(
    3
  )}-${radius}`;
}
export async function planPathWithCache(
  wayPoints: IPoint[],
  radius: number,
  pgmInfo: PgmInfo,
  rawGrid: PF.Grid
): Promise<IPoint[]> {
  if (wayPoints.length < 2) return [];

  /* 1. 取或建膨胀图（缓存优先） */
  const gKey = gridKey(radius, pgmInfo);
  let grid = inflatedGridCache.get(gKey);
  if (!grid) {
    const startGrid = world2grid(wayPoints[0].x, wayPoints[0].z, pgmInfo);
    const endGrid = world2grid(
      wayPoints[wayPoints.length - 1].x,
      wayPoints[wayPoints.length - 1].z,
      pgmInfo
    );
    //grid = inflateGrid(rawGrid, pgmInfo, radius, startGrid, endGrid);
    grid = inflateGrid(rawGrid, radius, pgmInfo.scale, startGrid, endGrid);
    inflatedGridCache.set(gKey, grid);
  }

  /* 2. 逐段寻路（路段缓存优先） */
  const fullPath: IPoint[] = [];
  for (let i = 0; i < wayPoints.length - 1; i++) {
    const start = wayPoints[i];
    const end = wayPoints[i + 1];
    const sKey = cacheKey(start, end, radius, pgmInfo);

    let segment: IPoint[];
    if (pathCache.has(sKey)) {
      segment = pathCache.get(sKey)!;
    } else {
      segment = singleJps(start, end, pgmInfo, grid);
      segment[segment.length - 1].stay = end.stay ?? 0;
      pathCache.set(sKey, segment);
    }

    if (i > 0 && segment.length) segment = segment.slice(1);
    fullPath.push(...segment);
  }
  return fullPath;
}

function singleJps(
  start: IPoint,
  goal: IPoint,
  pgmInfo: PgmInfo,
  grid: PF.Grid
): IPoint[] {
  const { gx: sx, gy: sy } = world2grid(start.x, start.z, pgmInfo);
  const { gx: gx, gy: gy } = world2grid(goal.x, goal.z, pgmInfo);

  const finder = new PF.JumpPointFinder({
    allowDiagonal: true,
    dontCrossCorners: true,
    heuristic: PF.Heuristic.chebyshev,
  });
  const path = finder.findPath(sx, sy, gx, gy, grid.clone());

  if (!path.length) {
    console.log(
      "路径不可达:",
      `(${start.x},${start.z})->(${goal.x},${goal.z})`
    );
    return [start, goal]; // 保底
  }

  const worldPath = path.map(([gx, gy]) => {
    const { x, z } = grid2world(gx, gy, pgmInfo);
    return { x, y: 0, z, stay: 0 } as IPoint;
  });

  return simplifyPath(worldPath);
}

/*const UN_WALKABLE_THRESHOLD = 0.8;
function inflateGrid(
  navGrid2D: PF.Grid,
  pgmInfo: PgmInfo,
  radius: number,
  startGrid: { gx: number; gy: number },
  endGrid: { gx: number; gy: number }
): PF.Grid {
  const { width, height, scale, data } = pgmInfo;
  const r = Math.ceil(radius / scale); // 膨胀格子数

  const matrix = navGrid2D.nodes.map((row) =>
    row.map((n) => (n.walkable ? 0 : 1))
  );
  const grid = new PF.Grid(matrix);
  // 2. 按灰度 + 矩形膨胀
  if (r > 0) {
    for (let y = 0; y < height; y++) {
      for (let x = 0; x < width; x++) {
        // 灰度值低于阈值视为障碍
        if (data[y * width + x] < UN_WALKABLE_THRESHOLD) {
          for (let dy = -r; dy <= r; dy++) {
            for (let dx = -r; dx <= r; dx++) {
              const nx = x + dx;
              const ny = y + dy;
              if (
                grid.isInside(nx, ny) &&
                !(nx === startGrid.gx && ny === startGrid.gy) && // 不把起点膨胀掉
                !(nx === endGrid.gx && ny === endGrid.gy) // 不把终点膨胀掉
              ) {
                grid.setWalkableAt(nx, ny, false);
              }
            }
          }
        }
      }
    }
  }
  return grid;
}*/

/**
 * 纯网格膨胀，不再依赖 pgmInfo
 * @param navGrid2D  原始导航网格
 * @param radius     膨胀半径（米）
 * @param scale      地图分辨率（米/格）
 * @param startGrid  起点栅格
 * @param endGrid    终点栅格
 */
function inflateGrid(
  navGrid2D: PF.Grid,
  radius: number,
  scale: number,
  startGrid: { gx: number; gy: number },
  endGrid: { gx: number; gy: number }
): PF.Grid {
  const r = Math.ceil(radius / scale); // 膨胀格子数
  const width = navGrid2D.width;
  const height = navGrid2D.height;

  // 1. 克隆一份可写网格
  const grid = navGrid2D.clone();

  // 2. 遍历原始节点，把不可走区域向外膨胀
  for (let y = 0; y < height; y++) {
    for (let x = 0; x < width; x++) {
      if (!navGrid2D.isWalkableAt(x, y)) {
        // 原始障碍
        for (let dy = -r; dy <= r; dy++) {
          for (let dx = -r; dx <= r; dx++) {
            const nx = x + dx;
            const ny = y + dy;
            if (
              grid.isInside(nx, ny) &&
              !(nx === startGrid.gx && ny === startGrid.gy) &&
              !(nx === endGrid.gx && ny === endGrid.gy)
            ) {
              grid.setWalkableAt(nx, ny, false);
            }
          }
        }
      }
    }
  }
  return grid;
}

/**
 * 这种方式，路径将只包含必要的导航点、转折点以及起点和终点
 * @param points
 * @returns {*[]}
 */
export function simplifyPath(points: Array<IPoint>) {
  const out = [points[0]]; // 始终保留起点

  // 计算方向向量
  function getDirectionVector(p1: IPoint, p2: IPoint) {
    return new THREE.Vector2(p2.x - p1.x, p2.z - p1.z).normalize();
  }

  // 计算两个向量之间的夹角
  function getAngle(v1: THREE.Vector2, v2: THREE.Vector2) {
    return Math.acos(v1.dot(v2));
  }

  let lastDirection = getDirectionVector(points[0], points[1]);

  for (let i = 1; i < points.length - 1; i++) {
    const currentDirection = getDirectionVector(points[i], points[i + 1]);
    const angle = getAngle(lastDirection, currentDirection);

    // 如果夹角大于阈值（例如 10 度），保留该点
    if (angle > Math.PI / 18) {
      // 10 度
      out.push(points[i]);
      lastDirection = currentDirection;
    }
  }

  out.push(points[points.length - 1]); // 始终保留终点
  return out;
}

export const getPathLength = (path: Array<IPoint>): number => {
  let len = 0;
  if (path && path.length > 1) {
    for (let i = 1; i < path.length; i++) {
      const dx = path[i].x - path[i - 1].x;
      const dz = path[i].z - path[i - 1].z;
      len += Math.hypot(dx, dz); // 欧氏距离
    }
  }
  return Number(len.toFixed(2));
};

export const cacheKey = (
  p0: IPoint,
  p1: IPoint,
  radius: number,
  pgmInfo: PgmInfo
) => {
  const { gx: gx0, gy: gy0 } = world2grid(p0.x, p0.z, pgmInfo);
  const { gx: gx1, gy: gy1 } = world2grid(p1.x, p1.z, pgmInfo);
  return `${gx0}-${gy0}-${gx1}-${gy1}-${radius}`;
};

// 世界坐标 -> 栅格坐标
export function world2grid(
  x: number,
  z: number,
  { width, height, scale }: PgmInfo
): { gx: number; gy: number } {
  const gx = Math.floor((x + (width * scale) / 2) / scale);
  const gy = Math.floor((z + (height * scale) / 2) / scale);
  return { gx, gy };
}

// 栅格坐标 -> 世界坐标
function grid2world(
  gx: number,
  gy: number,
  { width, height, scale }: PgmInfo
): { x: number; z: number } {
  const x = (gx - width / 2 + 0.5) * scale;
  const z = (gy - height / 2 + 0.5) * scale;
  return { x, z };
}
