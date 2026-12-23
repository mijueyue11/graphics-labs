#include <opencv2/opencv.hpp>
using namespace cv;

int main() {
    Mat src = imread("test.jpg", IMREAD_GRAYSCALE);
    if (src.empty())
        src = Mat(512, 512, CV_8UC1, Scalar(128));

    Mat gx, gy;
    Sobel(src, gx, CV_16S, 1, 0, 3);
    Sobel(src, gy, CV_16S, 0, 1, 3);

    Mat abs_gx, abs_gy;
    convertScaleAbs(gx, abs_gx);
    convertScaleAbs(gy, abs_gy);

    Mat sobelGrad;
    addWeighted(abs_gx, 0.5, abs_gy, 0.5, 0, sobelGrad);

    Mat sharpened;
    addWeighted(src, 1.0, sobelGrad, 1.0, 0, sharpened);

    imshow("原灰度图像", src);
    imshow("Sobel锐化后", sharpened);
    waitKey(0);
    return 0;
}
