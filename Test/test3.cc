#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>

int main()
{
    // Camera Module 3 Wide 是 CSI 摄像头，不是普通 USB 摄像头。
    // 这里使用 GStreamer 的 libcamerasrc，通过 libcamera 从摄像头读取画面。
    std::string pipeline =
        "libcamerasrc ! "
        "video/x-raw,width=640,height=480,framerate=30/1 ! "
        "videoconvert ! "
        "video/x-raw,format=BGR ! "
        "appsink drop=true max-buffers=1";

    // 使用 CAP_GSTREAMER 表示让 OpenCV 通过 GStreamer 管线打开摄像头
    cv::VideoCapture cap(pipeline, cv::CAP_GSTREAMER);

    // 判断摄像头是否成功打开
    if (!cap.isOpened())
    {
        std::cout << "无法打开 Camera Module 3 Wide。" << std::endl;
        std::cout << "请确认 rpicam-hello --list-cameras 能看到 imx708_wide，" << std::endl;
        std::cout << "并确认系统已安装 GStreamer 的 libcamera 插件。" << std::endl;
        return 1;
    }

    std::cout << "Camera Module 3 Wide 已打开，按 ESC 键退出。" << std::endl;

    while (true)
    {
        cv::Mat frame;

        // 从摄像头读取一帧图像，保存到 frame 中
        cap >> frame;

        // 如果读取失败，frame 会是空的
        if (frame.empty())
        {
            std::cout << "读取摄像头画面失败。" << std::endl;
            break;
        }

        // 实时显示摄像头画面
        cv::imshow("Camera Module 3 Wide", frame);

        // waitKey(1) 等待 1 毫秒并读取键盘输入
        // ESC 键的 ASCII 码是 27，按下 ESC 后退出循环
        int key = cv::waitKey(1);
        if (key == 27)
        {
            break;
        }
    }

    // 程序结束时释放摄像头资源并关闭窗口
    cap.release();
    cv::destroyAllWindows();

    return 0;
}
