export class Result {
  success: boolean;
  message: string;
  errors: string[];

  constructor(success: boolean, message: string, errors: string[] = []) {
    this.success = success;
    this.message = message;
    this.errors = errors;
  }

  static ok(message: string, errors: string[] = []): Result {
    return new Result(true, message, errors);
  }

  static fail(message: string, errors: string[] = []): Result {
    return new Result(false, message, errors);
  }

  hasErrors(): boolean {
    return this.errors.length > 0;
  }

  getErrorString(): string {
    return this.errors.join("\n");
  }
}
