#!/bin/bash

echo "=== 摄像头诊断脚本 ==="
echo "当前用户: $(whoami)"
echo "当前目录: $(pwd)"
echo ""

# 1. 检查摄像头设备
echo "1. 检查摄像头设备:"
ls -la /dev/video* 2>/dev/null || echo "  没有找到摄像头设备"
echo ""

# 2. 检查用户权限
echo "2. 检查用户权限:"
echo "  当前用户: $(whoami)"
echo "  用户组: $(groups)"
echo "  video组权限:"
ls -la /dev/video* 2>/dev/null | grep video || echo "  无法查看video设备权限"
echo ""

# 3. 检查进程占用
echo "3. 检查进程占用:"
ps aux | grep -i camera | grep -v grep || echo "  没有找到摄像头相关进程"
echo ""

# 4. 检查摄像头驱动
echo "4. 检查摄像头驱动:"
lsmod | grep -i video || echo "  没有找到视频驱动"
echo ""

# 5. 检查系统日志
echo "5. 检查系统日志:"
dmesg | grep -i camera | tail -5 || echo "  没有找到摄像头相关日志"
dmesg | grep -i video | tail -5 || echo "  没有找到视频相关日志"
echo ""

# 6. 尝试运行测试程序
echo "6. 尝试运行测试程序:"
if [ -f "./test_camera" ]; then
    echo "  运行测试程序..."
    ./test_camera
else
    echo "  编译测试程序..."
    g++ -Wall -std=c++11 -I/usr/include/opencv4 -o test_camera test_camera.cpp -lopencv_core -lopencv_videoio
    if [ $? -eq 0 ]; then
        echo "  编译成功，运行测试程序..."
        ./test_camera
    else
        echo "  编译失败"
    fi
fi
echo ""

echo "=== 诊断完成 ==="
