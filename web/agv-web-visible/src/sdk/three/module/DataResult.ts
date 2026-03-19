export class DataResult<T = any> {
  success: boolean;
  data: T | null;
  message: string;
  errors: string[];

  constructor(
    success: boolean,
    data: T | null,
    message: string,
    errors: string[] = []
  ) {
    this.success = success;
    this.data = data;
    this.message = message;
    this.errors = errors;
  }

  static ok<T>(data: T, message = "success"): DataResult<T> {
    return new DataResult(true, data, message);
  }

  static fail(message: string, errors: string[] = []): DataResult<null> {
    return new DataResult(false, null, message, errors);
  }

  hasErrors(): boolean {
    return this.errors.length > 0;
  }

  getErrorString(): string {
    return this.errors.join("\n");
  }
}
