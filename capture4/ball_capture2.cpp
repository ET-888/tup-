#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <vector>
#include <string>

int main() {
    cv::Mat img = cv::imread("../picture2.jpg");
    if (img.empty()) {
        std::cerr << "无法读取图片, 请检查路径!" << std::endl;
        return -1;
    }

    cv::Mat result = img.clone();
    cv::Mat hsv;
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);
    
    cv::Scalar lower_green = cv::Scalar(32, 40, 60); 
    cv::Scalar upper_green = cv::Scalar(85, 255, 255);
    cv::Mat mask;
    cv::inRange(hsv, lower_green, upper_green, mask);

    cv::Mat kernel_small = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(3, 3));
    cv::Mat kernel_big = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5, 5));
    cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel_small, cv::Point(-1,-1), 1);
    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel_big, cv::Point(-1,-1), 2); 

    cv::Mat dist;
    cv::distanceTransform(mask, dist, cv::DIST_L2, 3);
    cv::normalize(dist, dist, 0, 255, cv::NORM_MINMAX);
    dist.convertTo(dist, CV_8U);

    cv::Mat sure_fg;
    cv::threshold(dist, sure_fg, 0.3 * 255, 255, cv::THRESH_BINARY);

    cv::Mat kernel_final = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(3,3));
    cv::dilate(sure_fg, sure_fg, kernel_final, cv::Point(-1,-1), 1);

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(sure_fg, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    int count = 0;
    for (size_t i = 0; i < contours.size(); i++) {
        double area = cv::contourArea(contours[i]);
        if (area > 50 && area < 1200) { 
            cv::Point2f center;
            float radius;
            cv::minEnclosingCircle(contours[i], center, radius);

            double circularity = 4 * CV_PI * area / (radius * radius * CV_PI * CV_PI);
            if (circularity > 0.5) { 
                cv::circle(result, center, cvRound(radius * 1.3), cv::Scalar(0, 0, 255), 2);
                cv::circle(result, center, 2, cv::Scalar(0, 255, 0), -1);
                count++;
            }
        }
    }

    std::cout << "总共精准识别出 " << count << " 个小球" << std::endl;
    cv::Mat display_result, display_mask;
    cv::resize(result, display_result, cv::Size(), 0.5, 0.5);
    cv::resize(sure_fg, display_mask, cv::Size(), 0.5, 0.5);

    cv::imshow("Result (Red Circles)", display_result);
    cv::imshow("Mask (Sliced Balls)", display_mask);
    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}