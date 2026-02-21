#include "core/io/kitti_loader.hpp"

#include <array>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

namespace {

std::string BuildImagePath(const std::string& seq_path, const char* cam_dir, int frame_id) {
    char frame_buf[16];
    std::snprintf(frame_buf, sizeof(frame_buf), "%06d.png", frame_id);

    std::string path;
    path.reserve(seq_path.size() + 32);
    path.append(seq_path);
    path.push_back('/');
    path.append(cam_dir);
    path.push_back('/');
    path.append(frame_buf);
    return path;
}

std::string BuildSequencePath(const std::string& dataset_path, int sequence_id) {
    char seq_buf[8];
    std::snprintf(seq_buf, sizeof(seq_buf), "%02d", sequence_id);

    std::string path = dataset_path;
    if (!path.empty() && path.back() != '/') {
        path.push_back('/');
    }
    path.append("sequences/");
    path.append(seq_buf);
    return path;
}

}  // namespace

KittiLoader::KittiLoader(const std::string& dataset_path, int sequence_id)
    : KittiLoader(BuildSequencePath(dataset_path, sequence_id),
                  BuildSequencePath(dataset_path, sequence_id) + "/calib.txt") {}

KittiLoader::KittiLoader(const std::string& dataset_path, const std::string& calibration_file)
    : seq_path_(dataset_path) {
    if (!std::filesystem::exists(seq_path_)) {
        throw std::runtime_error("KITTI dataset path does not exist: " + seq_path_);
    }
    if (calibration_file.empty()) {
        throw std::invalid_argument("KITTI calibration file path is empty");
    }

    const std::string left_glob = seq_path_ + "/image_0/*.png";
    std::vector<cv::String> left_files;
    cv::glob(left_glob, left_files, false);
    max_frames_ = static_cast<int>(left_files.size());

    loadCalibration(calibration_file);
}

bool KittiLoader::hasNext() const { return frame_id_ < max_frames_; }

StereoFrame KittiLoader::next() {
    if (!hasNext()) {
        throw std::out_of_range("No more KITTI frames in sequence");
    }

    const int id = frame_id_++;
    const std::string left_path = BuildImagePath(seq_path_, "image_0", id);
    const std::string right_path = BuildImagePath(seq_path_, "image_1", id);

    StereoFrame frame;
    frame.frame_id = id;
    frame.left = cv::imread(left_path, cv::IMREAD_GRAYSCALE);
    frame.right = cv::imread(right_path, cv::IMREAD_GRAYSCALE);

    if (frame.left.empty() || frame.right.empty()) {
        throw std::runtime_error("Failed to load stereo pair for frame " + std::to_string(id));
    }
    return frame;
}

void KittiLoader::loadCalibration(const std::string& calib_file) {
    std::ifstream in(calib_file);
    if (!in) {
        throw std::runtime_error("Failed to open KITTI calibration file: " + calib_file);
    }

    std::array<double, 12> p0{};
    std::array<double, 12> p1{};
    bool have_p0 = false;
    bool have_p1 = false;

    std::string line;
    while (std::getline(in, line)) {
        if (line.rfind("P0:", 0) == 0) {
            if (std::sscanf(line.c_str(),
                            "P0: %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf",
                            &p0[0], &p0[1], &p0[2], &p0[3], &p0[4], &p0[5], &p0[6], &p0[7], &p0[8],
                            &p0[9], &p0[10], &p0[11]) == 12) {
                have_p0 = true;
            }
        } else if (line.rfind("P1:", 0) == 0) {
            if (std::sscanf(line.c_str(),
                            "P1: %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf",
                            &p1[0], &p1[1], &p1[2], &p1[3], &p1[4], &p1[5], &p1[6], &p1[7], &p1[8],
                            &p1[9], &p1[10], &p1[11]) == 12) {
                have_p1 = true;
            }
        }
        if (have_p0 && have_p1) {
            break;
        }
    }

    if (!have_p0 || !have_p1) {
        throw std::runtime_error("Calibration file missing P0/P1 in: " + calib_file);
    }

    fx_ = p0[0];
    fy_ = p0[5];
    cx_ = p0[2];
    cy_ = p0[6];

    const double tx0 = -p0[3] / p0[0];
    const double tx1 = -p1[3] / p1[0];
    baseline_ = tx1 - tx0;
}
