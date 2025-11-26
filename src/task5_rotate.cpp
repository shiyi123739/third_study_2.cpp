#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>

using namespace cv;
using namespace std;

int main() {
    // 读取输入图片
    Mat image = imread("../images/input.jpg");
    
    if (image.empty()) {
        cout << "错误：无法加载图片！" << endl;
        return -1;
    }
    
    cout << "=== 任务5: 图片旋转45度 ===" << endl;
    cout << "原图尺寸: " << image.cols << "x" << image.rows << endl;
    
    // 获取图像中心点 - 旋转的中心位置
    Point2f center(image.cols / 2.0f, image.rows / 2.0f);
    
    // 旋转角度（45度）
    double angle = 45.0;
    
    // 计算旋转矩阵
    // getRotationMatrix2D参数：中心点、角度、缩放比例
    Mat rotationMatrix = getRotationMatrix2D(center, angle, 1.0);
    
    // 计算旋转后的图像边界，确保旋转后图片完整显示
    double radians = angle * CV_PI / 180.0;  // 角度转弧度
    double sin_val = abs(sin(radians));
    double cos_val = abs(cos(radians));
    
    // 计算新图像的宽度和高度
    int new_width = int(image.rows * sin_val + image.cols * cos_val);
    int new_height = int(image.rows * cos_val + image.cols * sin_val);
    
    cout << "旋转后尺寸: " << new_width << "x" << new_height << endl;
    
    // 调整旋转矩阵的平移分量，使旋转后图像居中显示
    rotationMatrix.at<double>(0, 2) += (new_width / 2.0 - center.x);
    rotationMatrix.at<double>(1, 2) += (new_height / 2.0 - center.y);
    
    // 应用旋转变换
    Mat rotated;
    warpAffine(image, rotated, rotationMatrix, Size(new_width, new_height));
    
    // 显示结果
    namedWindow("原图", WINDOW_NORMAL);
    namedWindow("旋转45度", WINDOW_NORMAL);
    
    imshow("原图", image);
    imshow("旋转45度", rotated);
    
    // 保存结果
    imwrite("../images/output_rotated.jpg", rotated);
    
    cout << "✓ 旋转后的图片已保存: ../images/output_rotated.jpg" << endl;
    cout << "按任意键关闭窗口..." << endl;
    
    waitKey(0);
    
    return 0;
}