export const parsePGM = async (buffer: ArrayBuffer) => {
  const head = new TextDecoder("ascii").decode(buffer.slice(0, 500));
  const lines = head.split(/\r?\n/);
  let i = 0;
  const type = lines[i++].trim();
  while (lines[i].startsWith("#")) i++;
  const [width, height] = lines[i++].split(/\s+/).map(Number);
  const maxVal = Number(lines[i++]);

  if (maxVal > 255) throw new Error("仅支持 8-bit");

  const headerLen = lines.slice(0, i).join("\n").length + 1;
  let pixels;

  if (type === "P5") {
    // 直接使用 Uint8Array 视图，不复制
    const data8 = new Uint8Array(buffer, headerLen, width * height);
    // 创建 Float32Array 并就地计算，避免 JS 数组
    pixels = new Float32Array(width * height);
    for (let i = 0; i < data8.length; i++) {
      pixels[i] = data8[i] / 255;
    }
  } else if (type === "P2") {
    const txt = new TextDecoder("ascii").decode(buffer.slice(headerLen));
    const values = txt.trim().split(/\s+/).map(Number);
    // 同样使用 Float32Array
    pixels = new Float32Array(values.length);
    for (let i = 0; i < values.length; i++) {
      pixels[i] = values[i] / 255;
    }
  } else {
    throw new Error("只支持 P2/P5");
  }

  return { width, height, data: pixels };
};
