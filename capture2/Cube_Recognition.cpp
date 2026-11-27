#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
int main(){
    std::string path = "/home/et/桌面/ws/capture2/video.mp4";
    cv::VideoCapture cap(path);
    if (!cap.isOpened()){
        std::cerr << "无法打开视频！！" << std::endl;
        exit(-1);
    }
    cv::Mat cube;
    cv::Mat hsv;
    while(cap.read(cube)){
        if(cube.empty())
        break;
        int frameRed = 0;
    cv::cvtColor(cube, hsv, cv::COLOR_BGR2HSV);
    int Red = 0;
    int Blue = 0;
    int Yellow = 0;

    cv::Scalar lower_red_1 = cv::Scalar(0, 100, 100);
    cv::Scalar upper_red_1 = cv::Scalar(10, 255, 255);
    cv::Scalar lower_red_2 = cv::Scalar(160, 100, 100);
    cv::Scalar upper_red_2 = cv::Scalar(180, 255, 255);

    cv::Mat mask_1, mask_2, mask;
    cv::inRange(hsv, lower_red_1, upper_red_1, mask_1);
    cv::inRange(hsv, lower_red_2, upper_red_2, mask_2);

    //cv::imshow("mask_1", mask_1);
    //cv::imshow("mask_2", mask_2);
    //mask = mask_1 | mask_2;
    //cv::imshow("mask", mask);

    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(12, 12));


    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel);
    cv::imshow("mask", mask);

    std::vector<std::vector<cv::Point>> contours;

    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    cv::Mat result = cube.clone();

    for(int i = 0; i < contours.size(); i++){
        double area = cv::contourArea(contours[i]);
        if(area > 800 && area < 4000){
        cv::Rect boundingRect = cv::boundingRect(contours[i]);
            cv::rectangle(result, boundingRect, cv::Scalar(0, 0, 255), 3);
            frameRed++;
        }
    }

    cv::imshow("result",result);
    if(cv::waitKey(1)==27){
        break;
    }
    }





    return 0;
}