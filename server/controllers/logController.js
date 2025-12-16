import expressAsyncHandler from "express-async-handler";
import { Logs } from "../model/logModel.js";

// ===============================
// POST /api/add
// ===============================
export const setTrashLog = expressAsyncHandler(async (req, res) => {

  console.log("REQ BODY:", req.body);

  const distance = Number(req.body.distance) || 0;
  const ir = Number(req.body.ir) || 0;
  const moisture = req.body.moisture || "DRY";

  // ✅ Philippine local time (UTC+8)
  const now = new Date();
  const philippinesTime = new Date(now.getTime() + 8 * 60 * 60 * 1000);

  const trashLog = await Logs.create({
    distance,
    ir,
    moisture,
    datetime: philippinesTime
  });

  res.status(201).json({ trashLog });
});

// ===============================
// GET /api/logs
// ===============================
export const getTrashLogs = expressAsyncHandler(async (req, res) => {
  const trashLogs = await Logs.find({}).sort({ createdAt: -1 });
  res.status(200).json(trashLogs);
});
