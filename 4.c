// Build: gcc -O2 -fopenmp 4_image_omp.c -o image_omp -lgd
// Run:   ./image_omp input.png
// Needs libgd development files; writes grayscale outputs and color-coded schedule maps.
#include <stdio.h>
#include <stdlib.h>
#include <gd.h>
#include <omp.h>

#define THREADS 4

void grayColumn(gdImagePtr img, int x, int h) {
    for (int y = 0; y < h; y++) {
        int color = gdImageGetPixel(img, x, y);
        int avg = (gdImageRed(img, color) + gdImageGreen(img, color) +
                   gdImageBlue(img, color)) / 3;
        gdImageSetPixel(img, x, y, gdTrueColor(avg, avg, avg));
    }
}

void staticGray(gdImagePtr img, int w, int h, int *threadByRow) {
    #pragma omp parallel for num_threads(THREADS) schedule(static, 10)
    for (int x = 0; x < w; x++) {
        threadByRow[x] = omp_get_thread_num();
        grayColumn(img, x, h);
    }
}

void dynamicGray(gdImagePtr img, int w, int h, int *threadByRow) {
    #pragma omp parallel for num_threads(THREADS) schedule(dynamic, 50)
    for (int x = 0; x < w; x++) {
        threadByRow[x] = omp_get_thread_num();
        grayColumn(img, x, h);
    }
}

void guidedGray(gdImagePtr img, int w, int h, int *threadByRow) {
    #pragma omp parallel for num_threads(THREADS) schedule(guided, 50)
    for (int x = 0; x < w; x++) {
        threadByRow[x] = omp_get_thread_num();
        grayColumn(img, x, h);
    }
}

int threadColor(int thread) {
    static const int colors[THREADS] = {
        0x00e74c3c, 0x003498db, 0x002ecc71, 0x00f1c40f
    };
    return colors[thread];
}

int savePattern(const int *threadByRow, int w, int h, const char *schedule) {
    char filename[128];
    snprintf(filename, sizeof(filename), "schedule_%s_%d.png", schedule, w);

    gdImagePtr img = gdImageCreateTrueColor(w, h);

    for (int x = 0; x < w; x++) {
        int color = threadColor(threadByRow[x]);
        for (int y = 0; y < h; y++)
            gdImageSetPixel(img, x, y, color);
    }

    FILE *out = fopen(filename, "wb");

    gdImagePng(img, out);
    fclose(out);
    gdImageDestroy(img);
    return 1;
}

int saveImage(gdImagePtr img, int size) {
    char filename[64];
    snprintf(filename, sizeof(filename), "output_%d.png", size);

    FILE *out = fopen(filename, "wb");

    gdImagePng(img, out);
    fclose(out);
    return 1;
}

gdImagePtr loadResized(char *filename, int w, int h) {

    FILE *fp = fopen(filename, "rb");

    gdImagePtr original = gdImageCreateFromPng(fp);
    fclose(fp);

    gdImagePtr img = gdImageCreateTrueColor(w, h);

    gdImageCopyResampled(
        img, original,
        0, 0, 0, 0,
        w, h,
        gdImageSX(original),
        gdImageSY(original)
    );

    gdImageDestroy(original);

    return img;
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s <input.png>\n", argv[0]);
        return 1;
    }

    const int sizes[] = {256, 512, 1000, 2000};
    printf("Threads: %d\n", THREADS);

    for (int s = 0; s < 4; s++) {

        int w = sizes[s];
        int h = sizes[s];
        int *threadByRow = malloc((size_t)w * sizeof(*threadByRow));
        

        printf("\nImage Size: %d x %d\n", w, h);

        gdImagePtr img = loadResized(argv[1], w, h);
        
        double start = omp_get_wtime();
        staticGray(img, w, h, threadByRow);
        printf("Static (10): %f seconds\n", omp_get_wtime() - start);
        if (!savePattern(threadByRow, w, h, "static")) {
            gdImageDestroy(img);
            free(threadByRow);
            return 1;
        }
        gdImageDestroy(img);

        img = loadResized(argv[1], w, h);
        if (!img) {
            free(threadByRow);
            return 1;
        }
        start = omp_get_wtime();
        dynamicGray(img, w, h, threadByRow);
        printf("Dynamic (50): %f seconds\n", omp_get_wtime() - start);
        if (!savePattern(threadByRow, w, h, "dynamic")) {
            gdImageDestroy(img);
            free(threadByRow);
            return 1;
        }
        gdImageDestroy(img);

        img = loadResized(argv[1], w, h);
        if (!img) {
            free(threadByRow);
            return 1;
        }
        start = omp_get_wtime();
        guidedGray(img, w, h, threadByRow);
        printf("Guided (50): %f seconds\n", omp_get_wtime() - start);
        if (!savePattern(threadByRow, w, h, "guided") || !saveImage(img, w)) {
            gdImageDestroy(img);
            free(threadByRow);
            return 1;
        }
        gdImageDestroy(img);

        free(threadByRow);
    }

    return 0;
}