#include <opencv2/opencv.hpp>
using namespace cv;

int main() {
    Mat src = imread("test.jpg", IMREAD_COLOR);
    if (src.empty())
        src = Mat(512, 512, CV_8UC3, Scalar(100, 150, 200));
    Mat dst;
    medianBlur(src, dst, 5);
    imshow("原图像", src);
    imshow("中值模糊后", dst);
    waitKey(0);
    return 0;
}
