#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

#define DATA_SIZE 10

void calculate_stats_and_rank(double data[], double* avg, double* var, double* std_dev, int rank_list[]);
void print_results(double data[], int rank_list[], double avg, double var, double std_dev);

int main() {
    double data[DATA_SIZE];
    double average;
    double variance;
    double std_dev;
    int rank_list[DATA_SIZE];
    int i;

    printf("## 10개의 실수 데이터 입력\n");
    for (i = 0; i < DATA_SIZE; i++) {
        printf("순번 %d의 입력값: ", i + 1);
        if (scanf("%lf", &data[i]) != 1) {
            printf("오류: 유효한 실수를 입력해주세요. 프로그램을 종료합니다.\n");
            return 1;
        }
    }

    printf("\n========================================\n");

    calculate_stats_and_rank(data, &average, &variance, &std_dev, rank_list);

    print_results(data, rank_list, average, variance, std_dev);

    return 0;
}

void calculate_stats_and_rank(double data[], double* avg, double* var, double* std_dev, int rank_list[]) {
    int i, j;
    double sum = 0.0;
    double squared_diff_sum = 0.0;

    for (i = 0; i < DATA_SIZE; i++) {
        sum += data[i];
    }
    *avg = sum / DATA_SIZE;

    for (i = 0; i < DATA_SIZE; i++) {
        squared_diff_sum += pow(data[i] - *avg, 2);
    }
    *var = squared_diff_sum / DATA_SIZE;

    *std_dev = sqrt(*var);

    for (i = 0; i < DATA_SIZE; i++) {
        int rank = 1;
        for (j = 0; j < DATA_SIZE; j++) {
            if (data[j] > data[i]) {
                rank++;
            }
        }
        rank_list[i] = rank;
    }
}

void print_results(double data[], int rank_list[], double avg, double var, double std_dev) {
    int i;

    printf("## 결과 출력\n");

    printf("\n순번 | 입력값 | 순위\n");
    printf("-----|--------|-----\n");
    for (i = 0; i < DATA_SIZE; i++) {
        printf("%4d | %6.2lf | %4d\n", i + 1, data[i], rank_list[i]);
    }
    printf("  ...  \n");

    printf("\n--------------------\n");
    printf("전체 데이터 평균:   %.4lf\n", avg);
    printf("전체 데이터 분산:   %.4lf\n", var);
    printf("전체 데이터 표준편차: %.4lf\n", std_dev);
    printf("--------------------\n");
}