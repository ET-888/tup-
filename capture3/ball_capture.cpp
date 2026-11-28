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

    cv::Mat blur;
    cv::GaussianBlur(img, blur, cv::Size(3, 3), 0);

    cv::Mat hsv;
    cv::cvtColor(blur, hsv, cv::COLOR_BGR2HSV);
    
    cv::Scalar lower_green = cv::Scalar(30, 40, 40);
    cv::Scalar upper_green = cv::Scalar(77, 255, 255);
    
    cv::Mat mask;
    cv::inRange(hsv, lower_green, upper_green, mask);
    imshow("mask", mask);
    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5, 5));
       
cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel); 

    cv::Mat result = img.clone();
    int count = 0;

    std::vector<cv::Vec3f> circles;
    cv::HoughCircles(mask, circles, cv::HOUGH_GRADIENT, 1, 15 , 50, 12, 20, 40);
    
    for (size_t i = 0; i < circles.size(); i++) {
        cv::Vec3f c = circles[i];
       cv::Point center( cvRound(c[0]),cvRound(c[1]) );
       int radius = cvRound(c[2]);
        
       
    

    cv::circle(result, center, radius, cv::Scalar(0, 0, 255), 2);
    count++;
    
    std::cout << "识别到小球 " << count << " : 中心(" << center.x << "," << center.y << ") 半径=" << radius << std::endl;
}
            
        
    
    std::cout<<"总共识别到"<< count <<" 个小球"<<std::endl;

    cv::imshow("result", result);
    cv::waitKey(0); 
    cv::destroyAllWindows();
    return 0;
}
 