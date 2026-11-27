#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <vector>
#include <string>

int main() {
    // 1. 读取原图
    std::string path = "../picture4.jpg"; // 记得改成你实际测试图片的名字
    cv::Mat img = cv::imread(path);
    if (img.empty()) {
        std::cerr << "无法打开图片" << std::endl;
        return -1;
    }

    // 2. 高斯模糊降噪
    cv::Mat blur;
    cv::GaussianBlur(img, blur, cv::Size(5, 5), 0);

    // 3. 转 HSV，只提取绿色
    cv::Mat hsv;
    cv::cvtColor(blur, hsv, cv::COLOR_BGR2HSV);

    
    cv::Scalar lower_green = cv::Scalar(35, 50, 40);
    cv::Scalar upper_green = cv::Scalar(70, 200, 255);

    cv::Mat mask;
    cv::inRange(hsv, lower_green, upper_green, mask);

    // 4. 形态学操作 (消除噪点，让绿球的轮廓更完整)
    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5, 5));
    cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel);
    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel);

    // 5. 将原图灰度与 Mask 结合，背景全黑，只有绿球
    cv::Mat gray;
    cv::cvtColor(blur, gray, cv::COLOR_BGR2GRAY);
    cv::Mat mask_gray;
    cv::bitwise_and(gray, gray, mask_gray, mask);

    // 6. 霍夫圆检测 (参数为你专门针对绿色小球调优)
    std::vector<cv::Vec3f> circles;
    cv::HoughCircles(mask_gray, circles, cv::HOUGH_GRADIENT, 
        1.2,  // dp: 分辨率
        20,   // minDist: 绿色小球挨得很近，设为20左右，防止重叠漏检
        80,   // param1: Canny 高阈值，过滤弱边缘
        15,   // param2: 累加器阈值，因为有 Mask 辅助，调低一点保证小绿球不漏检
        8,    // minRadius: 最小半径，小绿球大概半径在 8-10 左右
        25);  // maxRadius: 最大半径，绿球都不大，设25足够，防止误检大球

    // 7. 绘制结果
    cv::Mat result = img.clone();
    int count = 0;
    
    for (size_t i = 0; i < circles.size(); i++) {
        cv::Vec3f circle = circles[i];
        cv::Point center(cvRound(circle[0]), cvRound(circle[1]));
        int radius = cvRound(circle[2]);

        // 画红圈标记，绿点标中心
        cv::circle(result, center, radius, cv::Scalar(0, 0, 255), 2);
        cv::circle(result, center, 2, cv::Scalar(0, 255, 0), -1);
        
        count++;
        std::cout << "识别到绿球 " << count << " : 中心(" << center.x << "," << center.y << ") 半径:" << radius << std::endl;
    }

    std::cout << "总共识别到 " << count << " 个绿色小球" << std::endl;

    // 8. 显示画面
    cv::imshow("debug_mask", mask);       // 调试：看二值化 Mask 是否只剩绿球
    cv::imshow("mask_gray", mask_gray);   // 调试：看扣掉背景后的灰度图
    cv::imshow("result", result);         // 最终结果
    cv::waitKey(0);
    cv::destroyAllWindows();
    return 0;
}