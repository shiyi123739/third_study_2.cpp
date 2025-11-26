#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {
    // 读取输入图片
    // 注意：程序在build目录运行，所以使用../images/相对路径
    Mat image = imread("../images/input.jpg");
    
    // 检查图片是否成功加载
    if (image.empty()) {
        cout << "错误：无法加载图片！" << endl;
        cout << "请检查 ../images/input.jpg 文件是否存在" << endl;
        return -1;
    }
    
    cout << "=== 任务1: 灰度图转换 ===" << endl;
    cout << "原图尺寸: " << image.cols << "x" << image.rows << endl;
    
    // 创建灰度图：将BGR颜色空间转换为灰度
    Mat grayImage;
    cvtColor(image, grayImage, COLOR_BGR2GRAY);
    
    // 创建显示窗口
    namedWindow("原图", WINDOW_NORMAL);
    namedWindow("灰度图", WINDOW_NORMAL);
    
    // 显示图片
    imshow("原图", image);
    imshow("灰度图", grayImage);
    
    // 保存灰度图
    imwrite("../images/output_grayscale.jpg", grayImage);
    
    cout << "✓ 灰度图已保存: ../images/output_grayscale.jpg" << endl;
    cout << "按任意键关闭窗口..." << endl;
    
    // 等待按键，然后关闭窗口
    waitKey(0);
    
    return 0;
}