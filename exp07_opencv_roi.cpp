#include <opencv2/opencv.hpp>
using namespace cv;

int main() {
    Mat src = imread("test.jpg", IMREAD_COLOR);
    if (src.empty()) {
        src = Mat(512, 512, CV_8UC3);
        for (int y = 0; y < src.rows; ++y)
            for (int x = 0; x < src.cols; ++x)
                src.at<Vec3b>(y, x) = Vec3b((uchar)(y % 256),
                                            (uchar)(x % 256), 128);
    }
    Rect roi(128, 256, 256, 128);
    Mat dst = src(roi).clone();
    imshow("原图像", src);
    imshow("选取的部分", dst);
    waitKey(0);
    return 0;
}
