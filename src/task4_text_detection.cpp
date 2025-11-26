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
    
    cout << "=== 任务4: 文字检测和红圈标记 ===" << endl;
    
    // 步骤1: 转换为灰度图 - 减少计算复杂度
    Mat gray;
    cvtColor(image, gray, COLOR_BGR2GRAY);
    
    // 步骤2: 二值化 - 将图像转换为黑白两色，便于轮廓检测
    // THRESH_BINARY_INV: 反相二值化（文字为白色，背景为黑色）
    // THRESH_OTSU: 自动计算最佳阈值
    Mat binary;
    threshold(gray, binary, 0, 255, THRESH_BINARY_INV | THRESH_OTSU);
    
    // 步骤3: 膨胀操作 - 连接相邻的文字区域，形成完整的文字块
    Mat kernel = getStructuringElement(MORPH_RECT, Size(5, 5));
    Mat dilated;
    dilate(binary, dilated, kernel);
    
    // 步骤4: 查找轮廓 - 找到所有连通区域
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(dilated, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    
    cout << "找到 " << contours.size() << " 个轮廓" << endl;
    
    // 步骤5: 在原图上用红圈绘制轮廓
    Mat result = image.clone();
    int valid_contours = 0;
    
    for (size_t i = 0; i < contours.size(); i++) {
        // 过滤掉太小的轮廓（可能是噪声）
        double area = contourArea(contours[i]);
        if (area > 100) {
            // 用红色绘制轮廓，线宽为2
            drawContours(result, contours, i, Scalar(0, 0, 255), 2);
            valid_contours++;
        }
    }
    
    cout << "有效轮廓数量: " << valid_contours << endl;
    
    // 显示处理结果
    namedWindow("原图", WINDOW_NORMAL);
    namedWindow("文字检测结果", WINDOW_NORMAL);
    
    imshow("原图", image);
    imshow("文字检测结果", result);
    
    // 保存结果
    imwrite("../images/output_text_detection.jpg", result);
    
    cout << "✓ 文字检测结果已保存: ../images/output_text_detection.jpg" << endl;
    cout << "按任意键关闭窗口..." << endl;
    
    waitKey(0);
    
    return 0;
}