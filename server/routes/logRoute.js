import express from "express";
import { setTrashLog, getTrashLogs } from "../controllers/logController.js";
export const logRouter = express.Router();

logRouter.post("/add", setTrashLog);
logRouter.get("/logs", getTrashLogs);
