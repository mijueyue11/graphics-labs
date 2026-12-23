#include <opencv2/opencv.hpp>
using namespace cv;

int main() {
    Mat src = imread("test.jpg", IMREAD_GRAYSCALE);
    if (src.empty())
        src = Mat(512, 512, CV_8UC1, Scalar(100));

    Mat dst;
    threshold(src, dst, 127, 255, THRESH_BINARY);

    imshow("原灰度图像", src);
    imshow("二值化后图像", dst);
    waitKey(0);
    return 0;
}
