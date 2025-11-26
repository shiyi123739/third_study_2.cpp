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
    
    cout << "=== 任务3: 单通道输出 ===" << endl;
    
    // 分离BGR三个通道
    // channels[0] -> 蓝色通道 (Blue)
    // channels[1] -> 绿色通道 (Green)  
    // channels[2] -> 红色通道 (Red)
    vector<Mat> channels;
    split(image, channels);
    
    // 创建单通道显示图像
    // 为了显示需要，我们将单通道转换为3通道图像
    Mat blueChannel, greenChannel, redChannel;
    
    // 蓝色通道：只显示蓝色，绿色和红色通道设为0
    Mat blueDisplay[] = {channels[0], Mat::zeros(image.size(), CV_8UC1), Mat::zeros(image.size(), CV_8UC1)};
    merge(blueDisplay, 3, blueChannel);
    
    // 绿色通道：只显示绿色，蓝色和红色通道设为0
    Mat greenDisplay[] = {Mat::zeros(image.size(), CV_8UC1), channels[1], Mat::zeros(image.size(), CV_8UC1)};
    merge(greenDisplay, 3, greenChannel);
    
    // 红色通道：只显示红色，蓝色和绿色通道设为0
    Mat redDisplay[] = {Mat::zeros(image.size(), CV_8UC1), Mat::zeros(image.size(), CV_8UC1), channels[2]};
    merge(redDisplay, 3, redChannel);
    
    // 创建显示窗口
    namedWindow("原图", WINDOW_NORMAL);
    namedWindow("蓝色通道", WINDOW_NORMAL);
    namedWindow("绿色通道", WINDOW_NORMAL);
    namedWindow("红色通道", WINDOW_NORMAL);
    
    // 显示各个通道
    imshow("原图", image);
    imshow("蓝色通道", blueChannel);
    imshow("绿色通道", greenChannel);
    imshow("红色通道", redChannel);
    
    // 保存各个通道
    imwrite("../images/output_blue_channel.jpg", blueChannel);
    imwrite("../images/output_green_channel.jpg", greenChannel);
    imwrite("../images/output_red_channel.jpg", redChannel);
    
    cout << "✓ 单通道图片已保存:" << endl;
    cout << "  - 蓝色通道: ../images/output_blue_channel.jpg" << endl;
    cout << "  - 绿色通道: ../images/output_green_channel.jpg" << endl;
    cout << "  - 红色通道: ../images/output_red_channel.jpg" << endl;
    cout << "按任意键关闭窗口..." << endl;
    
    waitKey(0);
    
    return 0;
}