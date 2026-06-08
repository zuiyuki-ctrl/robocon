#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

int main()
{
    // 要读取的图片路径，请把 image.jpg 换成你的实际图片文件名
    std::string inputPath = "image.jpg";

    // 绘制轮廓后的结果保存路径
    std::string outputPath = "contours.jpg";

    // 读取本地图片，默认读取为 BGR 彩色图
    cv::Mat image = cv::imread(inputPath);
    if (image.empty())
    {
        std::cout << "无法读取图片，请检查路径: " << inputPath << std::endl;
        return 1;
    }

    // 把彩色图转换为灰度图，方便后续二值化处理
    cv::Mat gray;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);

    // threshold 用来进行二值化：
    // 像素值大于阈值 127 的位置变成 255（白色），否则变成 0（黑色）
    cv::Mat binary;
    double thresholdValue = 127;
    double maxValue = 255;
    cv::threshold(gray, binary, thresholdValue, maxValue, cv::THRESH_BINARY);

    // findContours 会在二值图中寻找白色区域的边界，也就是轮廓
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;
    cv::findContours(binary, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    // 输出检测到的轮廓数量
    std::cout << "检测到轮廓数量: " << contours.size() << std::endl;

    // 在原图上绘制所有轮廓，颜色为绿色，线宽为 2
    cv::Mat result = image.clone();
    cv::drawContours(result, contours, -1, cv::Scalar(0, 255, 0), 2);

    // 保存绘制轮廓后的结果
    bool ok = cv::imwrite(outputPath, result);
    if (!ok)
    {
        std::cout << "保存图片失败: " << outputPath << std::endl;
        return 1;
    }

    std::cout << "轮廓结果已保存到: " << outputPath << std::endl;

    return 0;
}
