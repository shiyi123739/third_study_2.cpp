#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {
    // 读取输入图片
    Mat image = imread("../images/input.jpg");
    
    if (image.empty()) {
        cout << "错误：无法加载图片！" << endl;
        return -1;
    }
    
    cout << "=== 任务2: 白色背景变黑色 ===" << endl;
    
    // 复制原图，不修改原始图像
    Mat result = image.clone();
    
    // 定义白色范围的阈值 (BGR格式)
    // 白色在BGR颜色空间中接近(255,255,255)
    Scalar lower_white = Scalar(200, 200, 200);  // 白色下限
    Scalar upper_white = Scalar(255, 255, 255);  // 白色上限
    
    // 创建掩码：识别图像中的白色区域
    Mat mask;
    inRange(image, lower_white, upper_white, mask);
    
    // 将白色区域设置为黑色
    result.setTo(Scalar(0, 0, 0), mask);
    
    // 创建显示窗口
    namedWindow("原图", WINDOW_NORMAL);
    namedWindow("黑色背景", WINDOW_NORMAL);
    
    // 显示处理前后的对比
    imshow("原图", image);
    imshow("黑色背景", result);
    
    // 保存结果
    imwrite("../images/output_black_bg.jpg", result);
    
    cout << "✓ 黑色背景图片已保存: ../images/output_black_bg.jpg" << endl;
    cout << "按任意键关闭窗口..." << endl;
    
    waitKey(0);
    
    return 0;
}