#include <opencv2/opencv.hpp>
#include "core/io/kitti_loader.hpp"
#include <iostream>

int main(int argc, char** argv) {

    KittiLoader loader("/media/thanush/Ubuntu_File/kitti/dataset",0);


    std::cout << "fx=" << loader.fx()
               <<" fy=" << loader.fy()
               << "  baseline =" << loader.baseline() <<std::endl;
    
    for (int i =0;i<10 && loader.hasNext(); ++i) {
        StereoFrame f = loader.next();
        std::cout << "Frame" << f.frame_id
                  << " | L: " << f.left.cols << "x" << f.left.rows << std::endl; 
    }

    // if (argc < 2) {
    //     std::cerr << "Usage: run_kitti <path_to_image>\n";
    //     return 1;
    // }
    // cv::Mat img = cv::imread(argv[1], cv::IMREAD_GRAYSCALE);
    // if (img.empty()) {
    //     std::cerr << "Failed to load image: " << argv[1] << "\n";
    //     return 1;
    // }
    // std::cout << "Loaded image: " << img.cols << "x" << img.rows << "\n";
    // return 0;
}
