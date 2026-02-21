#pragma once
#include <opencv2/opencv.hpp>
#include <string>

struct StereoFrame {
    cv::Mat left;
    cv::Mat right;
    int frame_id;
};

class KittiLoader {
public:
    KittiLoader(const std::string& dataset_path, int sequence_id);
    KittiLoader(const std::string& dataset_path, const std::string& calibration_file);

    bool hasNext() const;
    StereoFrame next();

    double fx() const { return fx_; }
    double fy() const { return fy_; }
    double cx() const { return cx_; }
    double cy() const { return cy_; }
    double baseline() const { return baseline_; }

private:
    void loadCalibration(const std::string& calib_file);

    std::string seq_path_;
    int frame_id_ = 0;
    int max_frames_ = 0;

    double fx_ = 0.0, fy_ = 0.0, cx_ = 0.0, cy_ = 0.0;
    double baseline_ = 0.0;
};
