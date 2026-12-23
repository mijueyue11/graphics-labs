#include <opencv2/opencv.hpp>
using namespace cv;

int main() {
    Mat src = imread("test.jpg", IMREAD_GRAYSCALE);
    if (src.empty())
        src = Mat(512, 512, CV_8UC1, Scalar(128));

    Mat edges;
    Canny(src, edges, 50, 150, 3);

    imshow("原灰度图像", src);
    imshow("Canny边缘检测", edges);
    waitKey(0);
    return 0;
}
