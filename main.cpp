// Goruntu Isleme - Lab 9: Renkli Goruntuler
//
// Derleme:
//   g++ -O2 -std=c++17 main.cpp -o lab9 `pkg-config --cflags --libs opencv4`
// Calistirma:
//   ./lab9                 madde 2-5 (sonuclar "sonuclar" klasorune)
//   ./lab9 goster          ayni, resimleri ekranda da gosterir
//   ./lab9 kamera          madde 6, web kamerasi ile (ESC ile cikis)
//   ./lab9 video dosya.avi madde 6, kamera yerine video dosyasi ile
//   ./lab9 trafik klasor/  madde 7, klasordeki trafik isareti resimleri

#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace cv;
using namespace std;
namespace fs = std::filesystem;

bool ekrandaGoster = false;

void goster(const string& ad, const Mat& img) {
    if (!ekrandaGoster) return;
    imshow(ad, img);
    waitKey(0);
}

// ---------------------------------------------------------------- 2) 1000x1000 BMP

void madde2() {
    Mat kolaj = imread("faces_collage.jpg");
    if (kolaj.empty()) {
        cout << "faces_collage.jpg bulunamadi" << endl;
        return;
    }
    Mat r;
    resize(kolaj, r, Size(1000, 1000));
    imwrite("sonuclar/renkli_1000.bmp", r);

    Mat renkli = imread("sonuclar/renkli_1000.bmp");  // bmp dosyasini aciyoruz
    goster("renkli 1000x1000", renkli);
    Mat gri;
    cvtColor(renkli, gri, COLOR_BGR2GRAY);
    imwrite("sonuclar/gri_1000.bmp", gri);
    goster("gri", gri);

    long long b1 = (long long)fs::file_size("sonuclar/renkli_1000.bmp");
    long long b2 = (long long)fs::file_size("sonuclar/gri_1000.bmp");
    // bmp: 54 bayt baslik + (8 bitte 1024 bayt renk paleti) + piksel verisi (satirlar 4 baytin katina tamamlanir)
    long long t1 = 54 + 1000LL * ((1000 * 3 + 3) / 4 * 4);
    long long t2 = 54 + 1024 + 1000LL * ((1000 + 3) / 4 * 4);
    printf("[2] renkli 1000x1000x3: %lld bayt (hesap %lld) | gri 1000x1000x1: %lld bayt (hesap %lld) | oran %.2f\n", b1, t1, b2,
           t2, (double)b1 / b2);
}

// ---------------------------------------------------------------- 3) 8K resim, her pikseli 2'ye bolme

void madde3() {
    int W = 7680, H = 4320;
    Mat img(H, W, CV_8UC3);
    mt19937 gen(42);
    uniform_int_distribution<int> u(0, 40);
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            img.at<Vec3b>(y, x) = Vec3b((uchar)(x * 215 / W + u(gen)), (uchar)(y * 215 / H + u(gen)), (uchar)((x + y) % 256));
    imwrite("sonuclar/buyuk_8k.bmp", img);

    Mat acilan = imread("sonuclar/buyuk_8k.bmp");
    double enIyi = 1e9, toplam = 0;
    Mat sonuc;
    for (int tekrar = 0; tekrar < 5; tekrar++) {
        sonuc = acilan.clone();  // kopyalama sureye dahil degil
        auto t0 = chrono::high_resolution_clock::now();
        for (int y = 0; y < sonuc.rows; y++) {
            uchar* p = sonuc.ptr<uchar>(y);
            for (int x = 0; x < sonuc.cols * 3; x++) p[x] = p[x] / 2;
        }
        auto t1 = chrono::high_resolution_clock::now();
        double ms = chrono::duration<double, milli>(t1 - t0).count();
        enIyi = min(enIyi, ms);
        toplam += ms;
    }
    imwrite("sonuclar/yarim_8k.bmp", sonuc);
    printf("[3] 8K (%dx%dx3) her pikseli 2'ye bolme: en iyi %.2f ms, ortalama %.2f ms (5 tekrar)\n", W, H, enIyi, toplam / 5);
}

// ---------------------------------------------------------------- 4) renk uzaylari

// HSI (OpenCV'de yok): I = (R+G+B)/3, S = 1 - 3*min/(R+G+B), H = acos(...)
Mat bgrToHsi(const Mat& img) {
    Mat out(img.size(), CV_8UC3);
    for (int y = 0; y < img.rows; y++)
        for (int x = 0; x < img.cols; x++) {
            Vec3b p = img.at<Vec3b>(y, x);
            double b = p[0] / 255.0, g = p[1] / 255.0, r = p[2] / 255.0;
            double I = (r + g + b) / 3;
            double S = (r + g + b) > 0 ? 1 - 3 * min({r, g, b}) / (r + g + b) : 0;
            double pay = 0.5 * ((r - g) + (r - b));
            double payda = sqrt((r - g) * (r - g) + (r - b) * (g - b)) + 1e-10;
            double H = acos(max(-1.0, min(1.0, pay / payda))) * 180 / CV_PI;
            if (b > g) H = 360 - H;
            out.at<Vec3b>(y, x) = Vec3b((uchar)(H / 2), (uchar)(S * 255), (uchar)(I * 255));  // H 0-180 olarak saklandi
        }
    return out;
}

void madde4() {
    Mat img = imread("sonuclar/renkli_1000.bmp");
    if (img.empty()) return;
    Mat hsv, yuv, lab;
    cvtColor(img, hsv, COLOR_BGR2HSV);
    cvtColor(img, yuv, COLOR_BGR2YUV);
    cvtColor(img, lab, COLOR_BGR2Lab);
    imwrite("sonuclar/m4_hsv.bmp", hsv);
    imwrite("sonuclar/m4_hsi.bmp", bgrToHsi(img));
    imwrite("sonuclar/m4_yuv.bmp", yuv);
    imwrite("sonuclar/m4_lab.bmp", lab);
    cout << "[4] HSV, HSI, YUV ve Lab bmp olarak kaydedildi" << endl;
}

// ---------------------------------------------------------------- 5) ten tespiti

bool tenRGB(Vec3b p) {
    int b = p[0], g = p[1], r = p[2];
    int mx = max({r, g, b}), mn = min({r, g, b});
    return r > 95 && g > 40 && b > 20 && mx - mn > 15 && abs(r - g) > 15 && r > g && r > b;
}

bool tenYCbCr(Vec3b p) {  // p: OpenCV YCrCb sirasi (Y, Cr, Cb)
    return p[1] >= 133 && p[1] <= 173 && p[2] >= 77 && p[2] <= 127;
}

bool tenHSV(Vec3b p) {  // OpenCV HSV: H 0-179, S ve V 0-255
    int h = p[0], s = p[1], v = p[2];
    return (h <= 12 || h >= 167) && s >= 59 && s <= 173 && v >= 89;
}

Mat tenBoya(const Mat& img, const Mat& uzay, bool (*kural)(Vec3b)) {
    Mat out = img.clone();
    for (int y = 0; y < img.rows; y++)
        for (int x = 0; x < img.cols; x++)
            if (!kural(uzay.at<Vec3b>(y, x))) out.at<Vec3b>(y, x) = Vec3b(0, 0, 255);  // ten olmayan yer kirmizi
    return out;
}

void madde5() {
    Mat img = imread("faces_collage.jpg");
    if (img.empty()) return;
    Mat ycrcb, hsv;
    cvtColor(img, ycrcb, COLOR_BGR2YCrCb);
    cvtColor(img, hsv, COLOR_BGR2HSV);
    Mat a = tenBoya(img, img, tenRGB), b = tenBoya(img, ycrcb, tenYCbCr), c = tenBoya(img, hsv, tenHSV);
    imwrite("sonuclar/m5_ten_rgb.png", a);
    imwrite("sonuclar/m5_ten_ycbcr.png", b);
    imwrite("sonuclar/m5_ten_hsv.png", c);
    goster("ten RGB", a);
    goster("ten YCbCr", b);
    goster("ten HSV", c);
    auto oran = [&](const Mat& m) {
        Mat k;
        inRange(m, Scalar(0, 0, 255), Scalar(0, 0, 255), k);
        return 100.0 - 100.0 * countNonZero(k) / (m.rows * m.cols);
    };
    printf("[5] ten olarak isaretlenen piksel orani: RGB %%%.1f, YCbCr %%%.1f, HSV %%%.1f\n", oran(a), oran(b), oran(c));
}

// ---------------------------------------------------------------- 6) hareketli bolgede ten tespiti

void madde6(VideoCapture& cap, int maksKare) {
    Mat onceki, kare;
    int sayac = 0, kaydedilen = 0;
    while (cap.read(kare)) {
        sayac++;
        Mat gri;
        cvtColor(kare, gri, COLOR_BGR2GRAY);
        GaussianBlur(gri, gri, Size(5, 5), 0);
        if (onceki.empty()) {
            onceki = gri;
            continue;
        }
        Mat fark, maske;
        absdiff(gri, onceki, fark);
        threshold(fark, maske, 25, 255, THRESH_BINARY);
        dilate(maske, maske, Mat(), Point(-1, -1), 3);
        onceki = gri;

        double oran = (double)countNonZero(maske) / (maske.rows * maske.cols);
        Mat cikti = kare * 0.4;  // arka plan karartilir
        if (oran > 0.005) {      // yeterince piksel hareket ettiyse
            Rect roi = boundingRect(maske);
            kare(roi).copyTo(cikti(roi));
            Mat ycrcb;
            cvtColor(kare(roi), ycrcb, COLOR_BGR2YCrCb);
            for (int y = 0; y < roi.height; y++)
                for (int x = 0; x < roi.width; x++)
                    if (tenYCbCr(ycrcb.at<Vec3b>(y, x))) cikti.at<Vec3b>(roi.y + y, roi.x + x) = Vec3b(0, 255, 0);
            rectangle(cikti, roi, Scalar(0, 255, 255), 2);
        }
        char yazi[64];
        snprintf(yazi, sizeof yazi, "hareket: %%%.2f", oran * 100);
        putText(cikti, yazi, Point(10, 25), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(255, 255, 255), 2);

        if (ekrandaGoster) {
            imshow("hareket + ten", cikti);
            if (waitKey(1) == 27) break;
        } else if (sayac % 30 == 0 && kaydedilen < 4) {
            imwrite("sonuclar/m6_kare_" + to_string(sayac) + ".png", cikti);
            kaydedilen++;
        }
        if (maksKare > 0 && sayac >= maksKare) break;
    }
    cout << "[6] " << sayac << " kare islendi" << endl;
}

// ---------------------------------------------------------------- 7) kirmizi cemberli trafik isaretleri

Mat kirmiziMaske(const Mat& img) {
    Mat hsv, lab, m1, m2, m3;
    cvtColor(img, hsv, COLOR_BGR2HSV);
    inRange(hsv, Scalar(0, 100, 60), Scalar(10, 255, 255), m1);
    inRange(hsv, Scalar(160, 100, 60), Scalar(179, 255, 255), m2);
    cvtColor(img, lab, COLOR_BGR2Lab);
    vector<Mat> k;
    split(lab, k);
    m3 = k[1] > 150;  // a* kanali yuksekse kirmizi
    Mat maske = (m1 | m2) & m3;
    morphologyEx(maske, maske, MORPH_CLOSE, getStructuringElement(MORPH_ELLIPSE, Size(5, 5)));
    return maske;
}

// r1*R ile r2*R arasindaki halkada kirmizi piksel orani
double halkaKirmiziOrani(const Mat& maske, Vec3f c, double r1, double r2) {
    int toplam = 0, kirmizi = 0;
    for (int a = 0; a < 360; a += 3)
        for (double k = r1; k <= r2; k += 0.05) {
            int x = cvRound(c[0] + k * c[2] * cos(a * CV_PI / 180)), y = cvRound(c[1] + k * c[2] * sin(a * CV_PI / 180));
            if (x < 0 || y < 0 || x >= maske.cols || y >= maske.rows) continue;
            toplam++;
            if (maske.at<uchar>(y, x)) kirmizi++;
        }
    return toplam > 0 ? (double)kirmizi / toplam : 0;
}

// Hough halkanin ic ya da dis kenarini bulabilir; ikisine de bakilir. ici kirmizi olmamali (dolu sekiller elenir)
bool kirmiziCemberMi(const Mat& maske, Vec3f c) {
    bool halka = halkaKirmiziOrani(maske, c, 0.75, 1.0) > 0.4 || halkaKirmiziOrani(maske, c, 1.0, 1.25) > 0.4;
    bool iciBos = halkaKirmiziOrani(maske, c, 0.0, 0.5) < 0.3;
    return halka && iciBos;
}

void madde7(const string& klasor) {
    if (!fs::exists(klasor)) {
        cout << "[7] klasor bulunamadi: " << klasor << endl;
        return;
    }
    fs::create_directories("sonuclar/trafik");
    int resimSayisi = 0, bulunan = 0;
    for (auto& dosya : fs::recursive_directory_iterator(klasor)) {
        string uzanti = dosya.path().extension().string();
        transform(uzanti.begin(), uzanti.end(), uzanti.begin(), ::tolower);
        if (uzanti != ".jpg" && uzanti != ".jpeg" && uzanti != ".png" && uzanti != ".bmp") continue;
        Mat img = imread(dosya.path().string());
        if (img.empty()) continue;
        resimSayisi++;
        double olcek = 640.0 / max(img.cols, img.rows);
        if (olcek < 1) resize(img, img, Size(), olcek, olcek);

        Mat maske = kirmiziMaske(img);
        Mat bulanik;
        GaussianBlur(maske, bulanik, Size(9, 9), 2);
        vector<Vec3f> cemberler;
        HoughCircles(bulanik, cemberler, HOUGH_GRADIENT, 1, 40, 100, 15, 10, 300);

        bool var = false;
        for (auto& c : cemberler) {
            if (!kirmiziCemberMi(maske, c)) continue;
            var = true;
            circle(img, Point(cvRound(c[0]), cvRound(c[1])), cvRound(c[2]), Scalar(0, 255, 0), 3);
        }
        if (var) {
            bulunan++;
            imwrite("sonuclar/trafik/" + dosya.path().stem().string() + ".png", img);
        }
    }
    printf("[7] %d resimden %d tanesinde kirmizi cemberli isaret bulundu\n", resimSayisi, bulunan);
}

int main(int argc, char** argv) {
    fs::create_directories("sonuclar");
    string mod = argc > 1 ? argv[1] : "";

    if (mod == "kamera" || mod == "video") {
        VideoCapture cap;
        if (mod == "kamera")
            cap.open(0);
        else if (argc > 2)
            cap.open(argv[2]);
        if (!cap.isOpened()) {
            cout << "kamera/video acilamadi" << endl;
            return 1;
        }
        ekrandaGoster = (mod == "kamera");
        madde6(cap, mod == "kamera" ? 0 : 300);
        return 0;
    }
    if (mod == "trafik") {
        madde7(argc > 2 ? argv[2] : "traffic");
        return 0;
    }

    ekrandaGoster = (mod == "goster");
    madde2();
    madde3();
    madde4();
    madde5();
    return 0;
}
