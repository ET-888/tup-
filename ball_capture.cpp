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
        std::cerr << "无法打开图片" << std::endl;
        return -1;
    }

    cv::Mat hsv;
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);

    cv::Scalar lower_green = cv::Scalar(35, 40, 46);
    cv::Scalar upper_green = cv::Scalar(77, 255, 255);
    
    cv::Mat mask;
    cv::inRange(hsv, lower_green, upper_green, mask);

    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(3, 3));
    cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel);
    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel);

    cv::imshow("debug_mask", mask);
    std::vector<std::vector<cv::Point>> contours;
    
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    cv::Mat result = img.clone();
    int count = 0;

    for (size_t i = 0; i < contours.size(); i++) {
        double area = cv::contourArea(contours[i]);
        
       
        if (area > 20 && area < 50000) {
            
          
            cv::Point2f center2f;
            float radius_min;
            cv::minEnclosingCircle(contours[i], center2f, radius_min);
            
            double circularity = area / (3.14159 * radius_min * radius_min);
    if (circularity > 0.5) {
    cv::Point center = static_cast<cv::Point>(center2f);
    int radius = static_cast<int>(radius_min);

    cv::circle(result, center, radius, cv::Scalar(0, 0, 255), 2);
    count++;
    
    std::cout << "识别到小球 " << count << " : 中心(" << center.x << "," << center.y << ") 半径=" << radius << std::endl;
}
            }
        }
    std::cout<<"总共识别到"<< count <<" 个小球"<<std::endl;

    cv::imshow("result", result);
    cv::waitKey(0); 
    cv::destroyAllWindows();
    return 0;
}