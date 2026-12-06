import express from "express";
import cors from "cors";
import routes from "./src/routes.js";

const app = express();

app.use(express.json({ limit: "10kb" })); //limit
// CHANGE THIS
app.use(cors()); 

app.use("/", routes);

//error
app.use((err, req, res, next) => {
  console.error("Server error:", err?.message);
  res.status(500).json({ ok: false, error: "server_error" });
});

const PORT = process.env.PORT || 2026;
app.listen(PORT, () => console.log(`Backend listening on port ${PORT}`));
