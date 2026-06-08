#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    // Camera Module 3 Wide 是 CSI 摄像头，这里通过 GStreamer 的 libcamerasrc 读取画面
    std::string pipeline =
        "libcamerasrc ! "
        "video/x-raw,width=640,height=480,framerate=30/1 ! "
        "videoconvert ! "
        "video/x-raw,format=BGR ! "
        "appsink drop=true max-buffers=1";

    // 使用 CAP_GSTREAMER 告诉 OpenCV 通过 GStreamer 管线打开摄像头
    cv::VideoCapture cap(pipeline, cv::CAP_GSTREAMER);
    if (!cap.isOpened())
    {
        std::cout << "无法打开摄像头，请确认 rpicam-hello --list-cameras 能识别 imx708_wide。" << std::endl;
        return 1;
    }

    std::cout << "摄像头已打开，按 ESC 键退出。" << std::endl;

    while (true)
    {
        cv::Mat frame;
        cap >> frame;

        if (frame.empty())
        {
            std::cout << "读取摄像头画面失败。" << std::endl;
            break;
        }

        // OpenCV 读取到的图像默认是 BGR，这里转换到 HSV 颜色空间
        cv::Mat hsv;
        cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);

        // 红色在 HSV 的 H 通道上跨越 0 度，所以需要分成两个范围检测
        cv::Mat maskRed1;
        cv::Mat maskRed2;
        cv::inRange(hsv, cv::Scalar(0, 100, 100), cv::Scalar(10, 255, 255), maskRed1);
        cv::inRange(hsv, cv::Scalar(160, 100, 100), cv::Scalar(179, 255, 255), maskRed2);

        // 合并两个红色区域的掩膜，白色表示检测到红色的位置
        cv::Mat mask = maskRed1 | maskRed2;

        // 去除小噪点，让检测结果更稳定
        cv::erode(mask, mask, cv::Mat(), cv::Point(-1, -1), 1);
        cv::dilate(mask, mask, cv::Mat(), cv::Point(-1, -1), 2);

        // 在二值掩膜中寻找红色区域的轮廓
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        for (const auto &contour : contours)
        {
            double area = cv::contourArea(contour);

            // 过滤面积太小的区域，避免把噪声当成目标
            if (area < 500)
            {
                continue;
            }

            // 计算轮廓的外接矩形
            cv::Rect box = cv::boundingRect(contour);

            // 计算目标中心点坐标
            int centerX = box.x + box.width / 2;
            int centerY = box.y + box.height / 2;

            // 在原图上绘制矩形框和中心点
            cv::rectangle(frame, box, cv::Scalar(0, 255, 0), 2);
            cv::circle(frame, cv::Point(centerX, centerY), 4, cv::Scalar(255, 0, 0), -1);

            // 在画面上显示中心坐标
            std::string text = "Center: (" + std::to_string(centerX) + ", " + std::to_string(centerY) + ")";
            cv::putText(frame, text, cv::Point(box.x, box.y - 10),
                        cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 0), 2);

            // 同时在终端输出中心坐标，方便调试机器人控制逻辑
            std::cout << text << std::endl;
        }

        // 显示检测结果
        cv::imshow("Red Object Detection", frame);

        // 按 ESC 键退出
        int key = cv::waitKey(1);
        if (key == 27)
        {
            break;
        }
    }

    cap.release();
    cv::destroyAllWindows();

    return 0;
}
