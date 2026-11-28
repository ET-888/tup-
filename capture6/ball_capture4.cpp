#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <vector>
#include <string>

int main() {
    std::string path = "../picture4.jpg"; 
    cv::Mat img = cv::imread(path);
    if (img.empty()) {
        std::cerr << "无法打开图片" << std::endl;
        return -1;
    }

    cv::Mat blur;
    cv::GaussianBlur(img, blur, cv::Size(5, 5), 0);

    cv::Mat hsv;
    cv::cvtColor(blur, hsv, cv::COLOR_BGR2HSV);

    
    cv::Scalar lower_green = cv::Scalar(35, 50, 40);
    cv::Scalar upper_green = cv::Scalar(39, 165, 255);

    cv::Mat mask;
    cv::inRange(hsv, lower_green, upper_green, mask);

    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5, 5));
    cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel);
    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel);

    cv::Mat gray;
    cv::cvtColor(blur, gray, cv::COLOR_BGR2GRAY);
    cv::Mat mask_gray;
    cv::bitwise_and(gray, gray, mask_gray, mask);

    std::vector<cv::Vec3f> circles;
    cv::HoughCircles(mask_gray, circles, cv::HOUGH_GRADIENT, 1.2, 20, 80, 15, 8, 25);  

    cv::Mat result = img.clone();
    int count = 0;
    
    for (size_t i = 0; i < circles.size(); i++) {
        cv::Vec3f circle = circles[i];
        cv::Point center(cvRound(circle[0]), cvRound(circle[1]));
        int radius = cvRound(circle[2]);

        cv::circle(result, center, radius, cv::Scalar(0, 0, 255), 2);
        cv::circle(result, center, 2, cv::Scalar(0, 255, 0), -1);
        
        count++;
        std::cout << "识别到绿球 " << count << " : 中心(" << center.x << "," << center.y << ") 半径:" << radius << std::endl;
    }

    std::cout << "总共识别到 " << count << " 个绿色小球" << std::endl;

    cv::imshow("debug_mask", mask);        
    cv::imshow("mask_gray", mask_gray);   
    cv::imshow("result", result);         
    cv::waitKey(0);
    cv::destroyAllWindows();
    return 0;
}