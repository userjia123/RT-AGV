import * as THREE from "three";

declare module "three-pathfinding" {
  export class Pathfinding {
    static createZone(geometry: THREE.BufferGeometry): any;
    setZoneData(zoneID: string, zone: any): void;
    getZone(zoneID: string): any;
    getGroup(zoneID: string, position: THREE.Vector3): number;
    getClosestNode(
      position: THREE.Vector3,
      zoneID: string,
      groupID: number
    ): any;
    findPath(
      start: THREE.Vector3,
      end: THREE.Vector3,
      zoneID: string,
      groupID: number
    ): THREE.Vector3[];
    getRandomNode(zoneID: string, groupID: number): THREE.Vector3;
    zoneData: any;
  }
}
