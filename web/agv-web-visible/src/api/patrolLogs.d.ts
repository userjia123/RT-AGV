declare module "@/api/patrolLogs.js" {
  const patrolLogsApi: {
    savePatrolLog: (logData: any) => Promise<any>;
    getPatrolLogs: (date?: string) => Promise<any>;
    getPatrolLog: (filename: string) => Promise<any>;
    getPatrolImageUrl: (date: string, filename: string) => string;
    getPatrolDates: () => Promise<any>;
    exportLogsToFile: (logs: any[], filename?: string) => void;
    checkServiceAvailability: () => Promise<boolean>;
  };
  export default patrolLogsApi;
}
