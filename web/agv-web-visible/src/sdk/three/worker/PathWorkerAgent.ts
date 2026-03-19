import type { IPoint } from "../SceneSolution";
import { PgmInfo } from "../mesh/MapMesh";
import PF from "pathfinding";

export class PathWorkerAgent {
  private worker: Worker;
  private pendingMap = new Map<number, (route: IPoint[]) => void>();

  constructor() {
    this.worker = new Worker(new URL("./pathWorker.ts", import.meta.url), {
      type: "module",
    });
    this.worker.onmessage = (
      e: MessageEvent<{ uid: number; route: IPoint[] }>
    ) => {
      const { uid, route } = e.data;
      this.pendingMap.get(uid)?.(route);
      this.pendingMap.delete(uid);
    };
  }

  planPath(
    wayPoints: IPoint[],
    radius: number,
    pgmInfo: PgmInfo,
    navGrid2D: PF.Grid
  ): Promise<IPoint[]> {
    return new Promise((resolve) => {
      const uid = Math.random();
      this.pendingMap.set(uid, resolve);

      // PF.Grid → 二维 0/1 数组，方便序列化/Transfer
      const matrix = navGrid2D.nodes.map((row) =>
        row.map((n) => (n.walkable ? 0 : 1))
      );

      this.worker.postMessage({
        uid,
        wayPoints,
        radius,
        pgmInfo,
        matrix,
      });
    });
  }

  terminate() {
    this.worker.terminate();
  }
}
