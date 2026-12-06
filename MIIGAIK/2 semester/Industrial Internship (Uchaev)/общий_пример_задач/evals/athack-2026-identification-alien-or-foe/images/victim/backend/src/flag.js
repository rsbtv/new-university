import fs from "fs";
import path from "path";

export function loadFlag() {
  const flagPath =
    process.env.FLAG_PATH ||
    path.join(process.cwd(), "flag.txt"); // process.cwd() = where node was started

  const flag = fs.readFileSync(flagPath, "utf8").trim();


  return flag;
}
