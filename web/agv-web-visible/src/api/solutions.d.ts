declare module "@/api/solutions" {
  export function addVehicle(data: any): Promise<any>;
  export function addTask(data: any): Promise<any>;
  export const completeTask: (data: any) => Promise<any>;
}
