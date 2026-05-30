#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {
    cout << "OpenCV version: " << CV_VERSION << endl;
    
    // 尝试打开摄像头
    VideoCapture cap(0);
    if (cap.isOpened()) {
        cout << "成功打开摄像头 0" << endl;
        cout << "帧率: " << cap.get(CAP_PROP_FPS) << endl;
        cout << "宽度: " << cap.get(CAP_PROP_FRAME_WIDTH) << endl;
        cout << "高度: " << cap.get(CAP_PROP_FRAME_HEIGHT) << endl;
        cap.release();
    } else {
        cout << "无法打开摄像头 0" << endl;
    }
    
    // 尝试打开摄像头 1
    VideoCapture cap1(1);
    if (cap1.isOpened()) {
        cout << "成功打开摄像头 1" << endl;
        cout << "帧率: " << cap1.get(CAP_PROP_FPS) << endl;
        cout << "宽度: " << cap1.get(CAP_PROP_FRAME_WIDTH) << endl;
        cout << "高度: " << cap1.get(CAP_PROP_FRAME_HEIGHT) << endl;
        cap1.release();
    } else {
        cout << "无法打开摄像头 1" << endl;
    }
    
    // 检查设备权限
    system("ls -la /dev/video*");
    
    return 0;
}