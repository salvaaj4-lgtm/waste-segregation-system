import mongoose from "mongoose";

const logSchema = mongoose.Schema(
  {
    distance: {
      type: Number,
    },

    ir: {
      type: Number,
    },
    moisture: {
      type: String,
      enum: ["DRY", "WET"],
      default: "DRY",
    },
  },
  { timestamps: true }
);

export const Logs = mongoose.model("Logs", logSchema);
