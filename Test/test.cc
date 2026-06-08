#include <opencv2/opencv.hpp>
#include <iostream>

int main()
{
    // 要读取的图片路径，请把 image.jpg 换成你的实际图片文件名
    std::string inputPath = "image.jpg";

    // 边缘检测结果保存路径
    std::string outputPath = "edges.jpg";

    // imread 用来从本地文件读取图片，默认读取为 BGR 彩色图
    cv::Mat image = cv::imread(inputPath);

    // 如果读取失败，image 会是空的
    if (image.empty())
    {
        std::cout << "无法读取图片，请检查路径: " << inputPath << std::endl;
        return 1;
    }

    // 用于保存灰度图
    cv::Mat gray;

    // cvtColor 用来转换颜色空间，这里把 BGR 彩色图转换为灰度图
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);

    // 用于保存 Canny 边缘检测结果
    cv::Mat edges;

    // Canny 参数：输入灰度图、输出边缘图、低阈值、高阈值、Sobel 算子大小
    double lowThreshold = 50;
    double highThreshold = 150;
    int apertureSize = 3;

    // Canny 会找出图像中亮度变化明显的位置，也就是边缘
    cv::Canny(gray, edges, lowThreshold, highThreshold, apertureSize);

    // imwrite 用来把处理结果保存到指定位置
    bool ok = cv::imwrite(outputPath, edges);
    if (!ok)
    {
        std::cout << "保存图片失败: " << outputPath << std::endl;
        return 1;
    }

    std::cout << "图片已保存到: " << outputPath << std::endl;

    return 0;
}