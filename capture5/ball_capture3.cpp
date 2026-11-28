#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <vector>
#include <string>

int main() {
    std::string path = "../picture3.jpg";
    cv::Mat img = cv::imread(path);
    if (img.empty()) {
        std::cerr << "无法打开图片" << std::endl;
        return -1;
    }

    cv::Mat blur; 
    cv::GaussianBlur(img, blur, cv::Size(3, 3), 0);
    cv::Mat hsv;
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);

    cv::Scalar lower_light_green = cv::Scalar(30, 38, 180);
    cv::Scalar upper_light_green = cv::Scalar(50, 220, 255);
    cv::Mat mask;
    cv::inRange(hsv, lower_light_green, upper_light_green, mask);

    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(3, 3));
    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel);
    cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel);
    cv::imshow("mask", mask);

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    cv::Mat result = img.clone();
    int count = 0;

    for(size_t i = 0; i < contours.size(); i++){
        double area = cv::contourArea(contours[i]);

        if(area > 200 && area < 2000){
            cv::Point2f center;
            float radius;
            cv::minEnclosingCircle(contours[i], center, radius);
            cv::circle(result, center,cvRound(radius), cv::Scalar(0, 0, 255), 2);
            count++;

        }
    }

    std::cout << "识别到绿色小弹丸总数：" << count << std::endl;
    cv::imshow("Filtered Mask", mask);
    cv::imshow("Final Result", result);
    cv::waitKey(0);
    cv::destroyAllWindows();
    return 0;
}
//强制测试2026