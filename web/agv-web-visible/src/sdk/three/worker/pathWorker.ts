import { IPoint } from "../SceneSolution";
import { PgmInfo } from "../mesh/MapMesh";
import PF from "pathfinding";
import { planPathWithCache } from "../utils/PathUtils";

self.onmessage = async (
  e: MessageEvent<{
    uid: number;
    wayPoints: IPoint[];
    radius: number;
    pgmInfo: PgmInfo;
    matrix: number[][]; // 二维数组比 PF.Grid 好 Transfer
  }>
) => {
  const { uid, wayPoints, radius, pgmInfo, matrix } = e.data;

  // ✅ 重建 PF.Grid
  const rawGrid = new PF.Grid(matrix);

  // 计算
  const route = await planPathWithCache(wayPoints, radius, pgmInfo, rawGrid);

  // 把结果发回去
  self.postMessage({ uid, route });
};
