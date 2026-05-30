// 包含OpenCV头文件，用于图像处理和摄像头操作
#include <opencv2/opencv.hpp>
// 包含标准输入输出流头文件，用于打印信息
#include <iostream>
// 包含字符串头文件，用于处理字符串
#include <string>
// 包含时间库头文件，用于计算帧率
#include <chrono>
// 包含向量头文件，用于存储轮廓点
#include <vector>

// 使用OpenCV命名空间
using namespace cv;
// 使用标准命名空间
using namespace std;
// 使用时间命名空间
using namespace chrono;

// 绘制十字标记的函数
// 参数：img-图像，center-中心点，color-颜色，size-十字大小，thickness-线条粗细
void drawCross(Mat& img, Point center, Scalar color, int size = 10, int thickness = 2) {
    // 绘制水平线
    line(img, Point(center.x - size, center.y), Point(center.x + size, center.y), color, thickness);
    // 绘制垂直线
    line(img, Point(center.x, center.y - size), Point(center.x, center.y + size), color, thickness);
}

// 计算两条直线的交点
// 参数：p1,p2-第一条直线的两个点，p3,p4-第二条直线的两个点
// 返回：交点坐标
Point getIntersection(Point p1, Point p2, Point p3, Point p4) {
    // 提取点的坐标
    double x1 = p1.x, y1 = p1.y;
    double x2 = p2.x, y2 = p2.y;
    double x3 = p3.x, y3 = p3.y;
    double x4 = p4.x, y4 = p4.y;
    
    // 计算分母，用于判断两条直线是否平行
    // 分母 = (x1-x2)(y3-y4) - (y1-y2)(x3-x4)
    double denom = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
    
    // 如果分母接近0，说明两条直线平行或重合，返回四个点的平均值作为中心点
    if (abs(denom) < 1e-10) {
        return Point((int)((x1 + x2 + x3 + x4) / 4), (int)((y1 + y2 + y3 + y4) / 4));
    }
    
    // 使用直线交点公式计算交点坐标
    // 直线1方程: (y-y1)(x2-x1) = (x-x1)(y2-y1)
    // 直线2方程: (y-y3)(x4-x3) = (x-x3)(y4-y3)
    // 解方程组得到交点
    double t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / denom;
    double x = x1 + t * (x2 - x1);
    double y = y1 + t * (y2 - y1);
    
    // 返回交点坐标（转换为整数）
    return Point((int)x, (int)y);
}

// 检查矩形长宽比是否符合要求
// 参数：approx-多边形顶点，target_ratio-目标长宽比，tolerance-误差容忍度
// 返回：是否符合要求
bool checkAspectRatio(const vector<Point>& approx, double target_ratio, double tolerance) {
    // 计算四条边的长度
    double side1 = norm(Point2f(approx[0]) - Point2f(approx[1]));
    double side2 = norm(Point2f(approx[1]) - Point2f(approx[2]));
    double side3 = norm(Point2f(approx[2]) - Point2f(approx[3]));
    double side4 = norm(Point2f(approx[3]) - Point2f(approx[0]));
    
    // 找到最长边和最短边
    double max_side = max(max(side1, side2), max(side3, side4));
    double min_side = min(min(side1, side2), min(side3, side4));
    
    // 计算实际长宽比
    double actual_ratio = max_side / min_side;
    
    // 计算允许的最小和最大比例
    double min_ratio = target_ratio * (1 - tolerance);
    double max_ratio = target_ratio * (1 + tolerance);
    
    return (actual_ratio >= min_ratio && actual_ratio <= max_ratio);
}

int main() {
    // 设置环境变量，避免GTK/Qt后端的中文编码问题
    setenv("LANG", "en_US.UTF-8", 1);
    setenv("LC_ALL", "en_US.UTF-8", 1);
    setenv("DISPLAY", ":0.0", 1);
    setenv("XAUTHORITY", "/home/sunrise/.Xauthority", 1);
    
    // 尝试打开摄像头（直接使用V4L2后端，避免GStreamer问题）
    VideoCapture cap;
    bool opened = false;
    
    // 尝试不同的设备索引
    for (int i = 0; i < 3; i++) {
        cout << "尝试使用V4L2后端打开设备 " << i << endl;
        cap = VideoCapture(i, CAP_V4L2);
        if (cap.isOpened()) {
            cout << "成功打开摄像头设备 " << i << " (V4L2后端)" << endl;
            opened = true;
            break;
        } else {
            cout << "V4L2后端打开设备 " << i << " 失败" << endl;
        }
    }
    
    // 如果V4L2后端失败，尝试默认后端
    if (!opened) {
        cout << "V4L2后端全部失败，尝试默认后端" << endl;
        for (int i = 0; i < 3; i++) {
            cout << "尝试使用默认后端打开设备 " << i << endl;
            cap = VideoCapture(i);
            if (cap.isOpened()) {
                cout << "成功打开摄像头设备 " << i << " (默认后端)" << endl;
                opened = true;
                break;
            } else {
                cout << "默认后端打开设备 " << i << " 失败" << endl;
            }
        }
    }
    
    // 检查摄像头是否打开成功
    if (!opened) {
        cout << "无法打开任何摄像头设备" << endl;
        return -1;
    }
    
    // 设置摄像头参数
    // 设置图像编码格式为MJPG（运动JPEG），可以提高帧率
    cap.set(CAP_PROP_FOURCC, VideoWriter::fourcc('M', 'J', 'P', 'G'));
    // 设置摄像头分辨率为640x480
    cap.set(CAP_PROP_FRAME_WIDTH, 640);
    cap.set(CAP_PROP_FRAME_HEIGHT, 480);
    // 设置摄像头帧率为210帧/秒
    cap.set(CAP_PROP_FPS, 210);
    
    // 使用英文标题避免中文编码问题
    namedWindow("Camera", WINDOW_NORMAL);
    
    // 初始化帧率计算变量
    int frameCount = 0;        // 帧计数器
    double fps = 0.0;          // 当前帧率
    auto lastTime = high_resolution_clock::now();  // 上次计算帧率的时间
    
    // 矩形状态变量
    vector<Point> currentRect;  // 当前检测到的矩形
    vector<Point> stableRect;   // 稳定的矩形（用于显示）
    auto rectLostTime = high_resolution_clock::now();  // 矩形丢失时间
    const int RECT_PERSISTENCE_MS = 0;  // 矩形保持时间（毫秒）
    
    // 主循环，持续捕获和处理图像
    while (true) {
        // 创建Mat对象存储当前帧
        Mat frame;
        // 从摄像头捕获一帧图像
        cap >> frame;
        
        // 检查是否成功获取帧
        if (frame.empty()) {
            break;
        }
        
        // 将彩色图像转换为灰度图像
        Mat gray;
        cvtColor(frame, gray, COLOR_BGR2GRAY);
        
        // 高斯模糊，减少噪声
        GaussianBlur(gray, gray, Size(5, 5), 0);
        
        // Canny边缘检测，参数：输入图像，低阈值，高阈值，Sobel算子大小
        Mat edges;
        Canny(gray, edges, 50, 150, 3);
        
        // 查找轮廓
        vector<vector<Point>> contours;
        vector<Vec4i> hierarchy;
        findContours(edges, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
        
        // 存储有效的矩形（面积和顶点）
        vector<pair<double, vector<Point>>> validRectangles;
        
        // 遍历所有轮廓
        for (size_t i = 0; i < contours.size(); i++) {
            // 计算轮廓面积
            double area = contourArea(contours[i]);
            
            // 获取图像尺寸用于面积比例计算
            int img_width = frame.cols;
            int img_height = frame.rows;
            double img_area = img_width * img_height;
            
            // 过滤面积过小或过大的轮廓（0.1%到80%的图像面积）
            double min_area = img_area * 0.05;
            double max_area = img_area * 0.8;
            
            if (area >= min_area && area <= max_area) {
                // 多边形逼近，参数：轮廓，逼近精度（轮廓周长的2%），是否闭合
                vector<Point> approx;
                approxPolyDP(contours[i], approx, 0.02 * arcLength(contours[i], true), true);
                
                // 如果逼近后的多边形有4个顶点，可能是矩形
                if (approx.size() == 4) {
                    // 检查矩形长宽比是否符合26:17的要求（允许30%误差）
                    if (checkAspectRatio(approx, 26.0/17.0, 0.3)) {
                        // 存储矩形信息（面积和顶点）
                        validRectangles.push_back(make_pair(area, approx));
                    }
                }
            }
        }
        
        // 如果找到矩形，选择最大的一个
        if (!validRectangles.empty()) {
            // 按面积排序，找到最大的矩形
            sort(validRectangles.begin(), validRectangles.end(), 
                 [](const pair<double, vector<Point>>& a, const pair<double, vector<Point>>& b) {
                     return a.first > b.first;  // 降序排列
                 });
            
            // 获取最大的矩形
            currentRect = validRectangles[0].second;
            stableRect = currentRect;  // 立即更新稳定矩形
            rectLostTime = high_resolution_clock::now();  // 更新矩形丢失时间
        } else {
            // 没有找到矩形
            auto currentTime = high_resolution_clock::now();
            auto elapsed = duration_cast<milliseconds>(currentTime - rectLostTime).count();
            
            // 如果矩形已经丢失超过指定时间，才清空稳定矩形
            if (elapsed >= RECT_PERSISTENCE_MS) {
                stableRect.clear();
            }
        }
        
        // 绘制稳定的矩形
        if (!stableRect.empty()) {
            // 绘制矩形的四条边
            for (size_t j = 0; j < stableRect.size(); j++) {
                // 绘制连接相邻角点的线条
                line(frame, stableRect[j], stableRect[(j+1)%4], Scalar(0, 255, 0), 2);
                // 在每个角点绘制蓝色圆点
                circle(frame, stableRect[j], 5, Scalar(255, 0, 0), -1);
            }
            
            // 计算矩形的中心点（对角线交点）
            // stableRect[0]和stableRect[2]是对角点1
            // stableRect[1]和stableRect[3]是对角点2
            Point center = getIntersection(stableRect[0], stableRect[2], stableRect[1], stableRect[3]);
            // 在中心点绘制红色十字标记
            drawCross(frame, center, Scalar(0, 0, 255), 15, 2);
        }
        
        // 计算帧率
        frameCount++;
        auto currentTime = high_resolution_clock::now();
        auto elapsed = duration_cast<milliseconds>(currentTime - lastTime).count();
        
        // 每10帧计算一次帧率
        if (frameCount % 10 == 0) {
            fps = 10.0 / (elapsed / 1000.0);
            lastTime = currentTime;
        }
        
        // 在图像右上角显示帧率
        string fpsText = "FPS: " + to_string((int)fps);
        putText(frame, fpsText, Point(10, 30), FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 255, 0), 2);
        
        // 显示处理后的图像
        imshow("Camera", frame);
        
        // 等待按键，如果按下ESC键（ASCII码27），退出循环
        if (waitKey(1) == 27) {
            break;
        }
    }
    
    // 释放摄像头资源
    cap.release();
    // 关闭所有OpenCV窗口
    destroyAllWindows();
    
    // 程序结束
    return 0;
}