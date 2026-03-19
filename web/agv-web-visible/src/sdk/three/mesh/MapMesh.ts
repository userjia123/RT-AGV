export interface PgmInfo {
  width: number;
  height: number;
  data: Array<number>;
  scale: number;
  originX?: number;
  originZ?: number;
}

export class MapMesh {
  public pgmInfo!: PgmInfo;

  /* 2. 静态工厂：唯一入口，异步返回实例 */
  public static async create(buffer: ArrayBuffer): Promise<MapMesh> {
    const mesh = new MapMesh();
    mesh.pgmInfo = await mesh.parsePGM(buffer);
    return mesh;
  }

  /* ---------- PGM 解析 ---------- */
  private async parsePGM(buffer: ArrayBuffer): Promise<PgmInfo> {
    const headBytes = 500;
    const headTxt = new TextDecoder("ascii").decode(buffer.slice(0, headBytes));
    const lines = headTxt.split(/\r?\n/);
    let i = 0;
    const type = lines[i++].trim();
    while (lines[i].startsWith("#")) i++;
    const [width, height] = lines[i++].split(/\s+/).map(Number);
    const maxVal = Number(lines[i++]);
    if (maxVal > 255) throw new Error("仅支持 8-bit");

    // 计算数据起始
    const headerLen = lines.slice(0, i).join("\n").length + 1;
    let data8;
    if (type === "P5") {
      data8 = new Uint8Array(buffer, headerLen, width * height);
    } else if (type === "P2") {
      const txt = new TextDecoder("ascii").decode(buffer.slice(headerLen));
      data8 = new Uint8Array(txt.trim().split(/\s+/).map(Number));
    } else throw new Error("只支持 P2/P5");

    const data = Array.from(data8, (v) => v / 255);
    return { width, height, data, scale: 0.05 };
  }
}
