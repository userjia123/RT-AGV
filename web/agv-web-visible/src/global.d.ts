// global.d.ts
interface IdleDeadline {
  readonly didTimeout: boolean;
  timeRemaining(): number;
}

declare function requestIdleCallback(
  callback: (deadline: IdleDeadline) => void,
  options?: { timeout?: number }
): number;

declare function cancelIdleCallback(handle: number): void;

declare module "@/store" {
  import { Store } from "vuex";
  const store: Store<any>;
  export default store;
}

declare module "element-plus/dist/locale/zh-cn.mjs";

declare module "pathfinding" {
  export enum DiagonalMovement {
    Always = 1,
    Never = 2,
    IfAtMostOneObstacle = 3,
    OnlyWhenNoObstacles = 4,
  }

  export class Node {
    x: number;
    y: number;
    walkable: boolean;
    constructor(x: number, y: number, walkable?: boolean);
  }

  export class Grid {
    readonly width: number;
    readonly height: number;
    nodes: Node[][];

    constructor(width: number, height: number);
    constructor(matrix: number[][] | boolean[][]);
    constructor(
      width_or_matrix: number | any[],
      height?: number,
      matrix?: any[]
    );

    getNodeAt(x: number, y: number): Node;
    isWalkableAt(x: number, y: number): boolean;
    isInside(x: number, y: number): boolean;
    setWalkableAt(x: number, y: number, walkable: boolean): void;
    getNeighbors(node: Node, diagonalMovement: DiagonalMovement): Node[];
    clone(): Grid;
  }

  export class JumpPointFinder {
    constructor(options?: {
      allowDiagonal?: boolean;
      dontCrossCorners?: boolean;
      heuristic?: any;
    });
    findPath(
      x0: number,
      y0: number,
      x1: number,
      y1: number,
      grid: Grid,
      opt?: { diagonalMovement?: DiagonalMovement }
    ): [number, number][];
  }

  export namespace Heuristic {
    function chebyshev(dx: number, dy: number): number;
    function manhattan(dx: number, dy: number): number;
    function euclidean(dx: number, dy: number): number;
    /* 需要别的继续补 */
  }

  const PF: {
    Grid: typeof Grid;
    JumpPointFinder: typeof JumpPointFinder;
    DiagonalMovement: typeof DiagonalMovement;
    Heuristic: typeof Heuristic;
  };
  export = PF;
}
