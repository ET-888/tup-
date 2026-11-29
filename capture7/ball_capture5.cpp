#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp> 
#include <iostream>
#include <vector>
#include <string>

int main() {
    std::string path = "../picture5.jpg"; 
    cv::Mat img = cv::imread(path);
    if (img.empty()) {
        std::cerr << "无法打开图片" << std::endl;
        return -1;
    }
    cv::Mat blur;
    cv::GaussianBlur(img, blur, cv::Size(5, 5), 0); 
    cv::Mat hsv;
    cv::cvtColor(blur, hsv, cv::COLOR_BGR2HSV);
    cv::Scalar lower_light_green = cv::Scalar(35, 30, 30);
    cv::Scalar upper_light_green = cv::Scalar(85, 255, 255);
    
    cv::Mat mask;
    cv::inRange(hsv, lower_light_green, upper_light_green, mask);


    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(7, 7));
    cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel);  // 开运算：去掉小白点（白球反光）
    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel); // 闭运算：填补绿球内部的反光空洞

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    
    cv::Mat result = img.clone();
    int count = 0;

    for (size_t i = 0; i < contours.size(); i++) {
        double area = cv::contourArea(contours[i]);

        if (area > 150 && area < 5000) { 
            
            cv::Point2f center;
            float radius;
            cv::minEnclosingCircle(contours[i], center, radius);
            double circleArea = 3.14159 * radius * radius;
            double circularity = area / circleArea;
            if (circularity < 0.6) {
                continue; 
            }

            cv::circle(result, center, cvRound(radius), cv::Scalar(0, 0, 255), 2); 
            
            count++;
        }
    }

    std::cout << "识别到绿色小球总数: " << count << std::endl;
    cv::imshow("Mask", mask); 
    cv::imshow("Final Result", result);
    cv::waitKey(0);
    cv::destroyAllWindows();
    return 0;
}