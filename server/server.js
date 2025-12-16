import express from "express";
import dotenv from "dotenv";
import ip from "ip";
import cors from "cors";
import { connectDB } from "./config/db.js";
import { logRouter } from "./routes/logRoute.js";
import { errorHandler } from "./middleware/errorHandler.js";
import { notFound } from "./middleware/notFoundMiddleware.js";
import { logger } from "./middleware/loggerMiddleware.js";
import colors from "colors";

dotenv.config();
connectDB();

const PORT = 5000;
const app = express();

app.use(express.json());
app.use(express.urlencoded({ extended: true }));

app.use(cors());
app.use(logger);

app.use("/api", logRouter);

app.use(errorHandler);
app.use(notFound);

app.listen(PORT, () => {
  console.log(
    `Server running at http://${ip.address()}:${PORT}`.green.bold
  );
});
