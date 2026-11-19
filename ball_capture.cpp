#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <vector>
#include <string>

int main() {
    std::string path = "../picture1.jpg"; 
    cv::Mat img = cv::imread(path);
    
    if (img.empty()) {
        std::cerr << "无法打开图片！" << std::endl;
        return -1;
    }

    cv::Mat hsv;
    
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);

    cv::Scalar lower_green = cv::Scalar(35, 80, 80);
    cv::Scalar upper_green = cv::Scalar(85, 255, 255);
    
    cv::Mat mask;
    cv::inRange(hsv, lower_green, upper_green, mask);

    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5, 5));
    cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel); 

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    cv::Mat result = img.clone();
    int count = 0;

    for (size_t i = 0; i < contours.size(); i++) {
        double area = cv::contourArea(contours[i]);
        
        if (area > 100 && area < 2000) {
            
            cv::Point2f center;
            float radius;
            cv::minEnclosingCircle(contours[i], center, radius);
        
            double circularity = area / (3.14159 * radius * radius);
            
            if (circularity > 0.7) { 
                cv::circle(result, center, (int)radius, cv::Scalar(0, 0, 255), 2);
                count++;
            }
        }
    }

    cv::imshow("result", result);
    
    cv::waitKey(0); 
    return 0;
}