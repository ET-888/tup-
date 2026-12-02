#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
int main(){
    std::string path = "/home/et/桌面/ws/capture1/picture/苹果.jpg";
    cv::Mat apple = cv::imread(path);
    if (apple.empty()){
        std::cerr << "无法打开图片！！" << std::endl;
        exit(-1);
    }
    cv::Mat hsv;
    cv::cvtColor(apple, hsv, cv::COLOR_BGR2HSV);
    cv::imshow("hsv",hsv);
    cv::waitKey();

    cv::Scalar lower_red_1 = cv::Scalar(0, 50, 50);
    cv::Scalar upper_red_1 = cv::Scalar(10, 255, 255);


    cv::Scalar lower_red_2 = cv::Scalar(160, 50, 50);
    cv::Scalar upper_red_2 = cv::Scalar(180, 255, 255);
    cv::Mat mask_1, mask_2, mask;
    cv::inRange(hsv, lower_red_1, upper_red_1, mask_1);
    cv::inRange(hsv, lower_red_2, upper_red_2, mask_2);

    cv::imshow("mask_1", mask_1);
    cv::imshow("mask_2", mask_2);
    mask = mask_1 | mask_2;
    cv::imshow("mask", mask);

    //cv::waitKey();

    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(12, 12));


    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel);
    cv::imshow("mask", mask);
    cv::waitKey();

    std::vector<std::vector<cv::Point>> contours;

    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    cv::Mat result = apple.clone();

    for(int i = 0; i < contours.size(); i++){
        cv::drawContours(result, contours, i, cv::Scalar(0, 255, 0), 5);
    }

    cv::imshow("result", result);
    cv::waitKey();





    return 0;
}