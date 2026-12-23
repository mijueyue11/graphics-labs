#include <opencv2/opencv.hpp>
using namespace cv;

int main() {
    Mat src = imread("test.jpg", IMREAD_GRAYSCALE);
    if (src.empty()) {
        src = Mat(512, 512, CV_8UC1);
        for (int y = 0; y < 512; ++y)
            for (int x = 0; x < 512; ++x)
                src.at<uchar>(y, x) = (uchar)((x + y) % 256);
    }

    Mat srcFloat;
    src.convertTo(srcFloat, CV_32F);

    int m = getOptimalDFTSize(src.rows);
    int n = getOptimalDFTSize(src.cols);
    Mat padded;
    copyMakeBorder(srcFloat, padded, 0, m - src.rows, 0, n - src.cols,
                   BORDER_CONSTANT, Scalar::all(0));

    Mat planes[] = {Mat_<float>(padded), Mat::zeros(padded.size(), CV_32F)};
    Mat complexI;
    merge(planes, 2, complexI);
    dft(complexI, complexI);

    split(complexI, planes);
    magnitude(planes[0], planes[1], planes[0]);
    Mat mag = planes[0];
    mag += Scalar::all(1);
    log(mag, mag);

    mag = mag(Rect(0, 0, mag.cols & -2, mag.rows & -2));
    int cx = mag.cols / 2;
    int cy = mag.rows / 2;
    Mat q0(mag, Rect(0, 0, cx, cy));
    Mat q1(mag, Rect(cx, 0, cx, cy));
    Mat q2(mag, Rect(0, cy, cx, cy));
    Mat q3(mag, Rect(cx, cy, cx, cy));
    Mat tmp;
    q0.copyTo(tmp); q3.copyTo(q0); tmp.copyTo(q3);
    q1.copyTo(tmp); q2.copyTo(q1); tmp.copyTo(q2);
    normalize(mag, mag, 0, 1, NORM_MINMAX);

    Mat inverse;
    idft(complexI, inverse, DFT_INVERSE | DFT_REAL_OUTPUT);
    inverse = inverse(Rect(0, 0, src.cols, src.rows));
    normalize(inverse, inverse, 0, 255, NORM_MINMAX);
    Mat result;
    inverse.convertTo(result, CV_8U);

    imshow("原灰度图像", src);
    imshow("傅立叶幅度谱", mag);
    imshow("逆变换还原图像", result);
    waitKey(0);
    return 0;
}
