#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <numeric>

using namespace cv;
using namespace std;

// Funcion para calcular la varianza con un kernel de tamanio 3x3 
double calcularVarianza(const Mat& img, int centroFila, int centroColumna, int kernelSize) {
    int mitadK = kernelSize / 2;
    double sumB = 0, sumG = 0, sumR = 0;
    int cont = 0;

    for (int i = -mitadK; i <= mitadK; i++) {
        for (int j = -mitadK; j <= mitadK; j++) {
            if (centroFila + i >= 0 && centroFila + i < img.rows && 
                centroColumna + j >= 0 && centroColumna + j < img.cols) {
                Vec3b pixel = img.at<Vec3b>(centroFila + i, centroColumna + j);
                sumB += pixel[0]; sumG += pixel[1]; sumR += pixel[2];
                cont++;
            }
        }
    }
    double mitadKB = sumB / cont; double mitadKG = sumG / cont; double mitadKR = sumR / cont;

    double varS = 0;
    for (int i = -mitadK; i <= mitadK; i++) {
        for (int j = -mitadK; j <= mitadK; j++) {
            if (centroFila + i >= 0 && centroFila + i < img.rows && 
                centroColumna + j >= 0 && centroColumna + j < img.cols) {
                Vec3b pixel = img.at<Vec3b>(centroFila + i, centroColumna + j);
                varS += pow(pixel[0] - mitadKB, 2) + pow(pixel[1] - mitadKG, 2) + pow(pixel[2] - mitadKR, 2);
            }
        }
    }
    return varS / cont; //retornamos la varianza
}

// Función de saturación donde establecemos que si el color esta por encima del umbral que establecimos entonces tien que ser un color saturado
bool colorFuerte(Vec3b pixel, int umbralSaturacion) {
    uchar b = pixel[0];
    uchar g = pixel[1];
    uchar r = pixel[2];
    uchar maxVal = max({b, g, r});
    uchar minVal = min({b, g, r});
    return (maxVal - minVal) > umbralSaturacion;
}

/////////////////////////////////////////////////

int main() {

    string filename = "../image.png"; 
    Mat src = imread(filename);
    Mat dst = src.clone();

    Mat mascaraRuido = Mat::zeros(src.size(), CV_8UC1);

    vector<int> ruidoPorFila(src.rows, 0);

    int kernel = 3; 
    double umbralVarianza = 1.5; 
    int umbralSaturacion = 40; 

    for (int i = 0; i < src.rows; i++) {
        for (int j = 0; j < src.cols; j++) {
            double varianza = calcularVarianza(src, i, j, kernel);
            Vec3b pixel = src.at<Vec3b>(i, j);

            if (varianza < umbralVarianza && colorFuerte(pixel, umbralSaturacion)) {    //Vemos la textura y el color
                mascaraRuido.at<uchar>(i, j) = 255;                                     //La mascara le pintamos de blanco
                ruidoPorFila[i]++;
            } 
        }
    }

    int grosorB = 2; // Pongo dos pixeles para pintar porque con uno quedan todavia pixeles sueltos de color
    Mat elemento = getStructuringElement(MORPH_ELLIPSE, Size(2*grosorB+1, 2*grosorB+1));
    dilate(mascaraRuido, mascaraRuido, elemento);

    for(int i=0; i<src.rows; i++){
        for(int j=0; j<src.cols; j++){
            if(mascaraRuido.at<uchar>(i,j) == 255){
                dst.at<Vec3b>(i,j) = Vec3b(0,0,0);            // Pintoe l borde de negro
            }
        }
    }

    cout << "\nFrecuencia:" << endl;                          //Vemos el ruido detectado
    int umbralDeteccionFila = src.cols * 0.1; 
    int lastRow = -1;
    
    for(int i=0; i<src.rows; i++) {
        if(ruidoPorFila[i] > umbralDeteccionFila) {
            if (lastRow == -1 || (i - lastRow) > 50) { 
                cout << "Ruido por la fila: " << i << endl;
                lastRow = i;
            }
        }
    }

    namedWindow("ImagenFinal", WINDOW_NORMAL);
    resizeWindow("ImagenFinal", 500, 500);
    imshow("ImagenFinal", dst);
    namedWindow("Mascara", WINDOW_NORMAL);
    resizeWindow("Mascara", 500, 500);
    imshow("Mascara", mascaraRuido);
    imwrite("ImagenFinal.png", dst);
    waitKey(0);
    return 0;
}