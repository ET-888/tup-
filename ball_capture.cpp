#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <vector>
#include <string>

int main() {
    std::string path = "../picture2.jpg"; 
    cv::Mat img = cv::imread(path);
    
    if (img.empty()) {
        std::cerr << "无法打开图片！" << std::endl;
        return -1;
    }

    cv::Mat hsv;
    
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);

    cv::Scalar lower_green = cv::Scalar(35, 80, 50);
    cv::Scalar upper_green = cv::Scalar(85, 255, 255);
    
    cv::Mat mask;
    cv::inRange(hsv, lower_green, upper_green, mask);

    cv::Mat erode_kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(7, 7));
    cv::Mat erode_mask;
    cv::erode(mask, erode_mask, erode_kernel);

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(erode_mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    cv::Mat result = img.clone();
    int count = 0;

    for (size_t i = 0; i < contours.size(); i++) 
    {
        double area = cv::contourArea(contours[i]);
        
        if (area > 400 && area < 1000) 
        {
    {
            cv::Point2f center;
            float radius;
            cv::minEnclosingCircle(contours[i], center, radius);
            int draw_radius = 18;
                
                    cv::circle(result, center, (int)radius, cv::Scalar(0, 0, 255), 2);
                    count++;
                }
            }
        }

    cv::imshow("result", result);
    
    cv::waitKey(0); 
    return 0;
    }