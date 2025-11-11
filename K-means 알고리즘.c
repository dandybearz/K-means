#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define mount 100000
#define total 10000
#define K 3


typedef struct
{
	double x, y;
}Point;


int main()
{
	Point data[total];
	Point centroids[K]; //중심점(군집)

    srand(42);//시드를 고정해서 매번 동일한결과값을 얻기위한것.
                // 매번 값을 바꾸려면 srand(time(NULL)); 로 설정하면됨.

	for (int i = 0; i < total; i++)
	{
		data[i].x = (rand() % mount) / 100.0;//데이터 1만개를생성 할때 x,y를 각각 천개씩 할때 중복인 수가나올 확률을
		data[i].y = (rand() % mount) / 100.0;//낮추기 위해서 소수점 2자리까지 나오게해서 데이터 1만개를 뽑게되면
	}										 //중복이 나올확률이 현저히 적어지게 될꺼라 생각함(정수에서 실수로 바꿈)

	for (int i = 0; i < K; i++) {
		int randIndex = rand() % 10000;
		centroids[i] = data[randIndex]; //중심점의 값을 랜덤값 뽑음.(구조체이기때문에 i값만 뽑으면 x,y값이 구조체안에있음.
	}

    int labels[total]; // 밑 for문에서 i번 데이터가 어디 중심점에 들어가는지 저장하는 변수.
                       //어느 중심점에 속하는지를 알기위한것.(군집)

    int changed; // 반복문의 끝을 알기위해 사용하는 변수.(중심점이 변경되는지 확인하는것.)
                 // do while의 조건을 넣기위한것.

    int finalCounts[K] = { 0 }; // 중심점에 속한 데이터의 개수의 출력을 위해서  count[k]를 복사하기위한것.
                                //3개의 군집중 어느곳에 속한 군집이 몇개의 데이터와 가까운지를 저장하기위한것.!

    do 
    {
        changed = 0; // 이번 루프에서 중심점이 바뀌었는지를 추적하기 위해 0으로 초기화
                     // 아래 조건문에서 변경점이있다면 changed는 1로 초기화되고 다시 반복을하게됨.//
                     // 반복 시작시 다시 0으로 초기화.

        
        for (int i = 0; i < total; i++) // 모든 데이터를 반복!
        {
            double minDist = 1000000;    // 현재 데이터가 가장 가까운 중심점까지의 최소 거리. 
                                         // 처음엔 매우 큰 값으로 설정
                                         // 작은 값으로 설정하면 어느군집과 가까운지를 정확히 측정하지 못하기때문에
                                         // 가장 큰값으로 설정을해두고 하면된다.

            int bestCluster = -1;        // 가장 가까운 중심점(군집)의 인덱스를 저장할 변수. 아직 결정되지 않았으니 -1
                                         // 중심점과 비교하고 changed를 초기화할지 말지 결정할 용도.

            for (int j = 0; j < K; j++) //데이터 하나를 돌릴때 중심점을 비교!
            {
                double dx = data[i].x - centroids[j].x; // 현재 데이터와 중심점의 x 좌표 차이
                double dy = data[i].y - centroids[j].y; // 현재 데이터와 중심점의 y 좌표 차이
                double dist = dx * dx + dy * dy;        // 두 점 사이의 거리를 제곱해서 더해줌 (방향삭제.)
                                                        // 원래는 루트를 적용해야했으나 거리만 비교하기위한것으로 
                                                        // 루트를 제외함(루트를 넣으면 계산이복잡해지고 느려질거라생각)


                if (dist < minDist) //중심점과 위에서 설정했던 최소 중심점변수와 비교 
                {
                    minDist = dist;       // 최소 거리를 초기화.
                    bestCluster = j;      // 최소 거리변경시 최소 중심점 변수를 초기화(몇번째 중심점인지 j로 인식)
                }
            }

            if (labels[i] != bestCluster) // 데이터(i번째)와 가까운 중심점이 다를경우 
            {
                labels[i] = bestCluster;  // 해당 데이터를 새로운 중심점으로 초기화
                changed = 1;              // 중심점 이동 발생했으므로 changed를 1로 초기화(반복을 위해서.)
            }
        }

        Point newCentroids[K] = { 0 }; //해당 중심점에 속한 데이터의 평균 좌표를 구하기위한 변수.

        int counts[K] = { 0 }; //데이터의 평균을 내기위해서 데이터의 수를 카운트 하기위한 변수.                           

        for (int i = 0; i < total; i++)  //중심점의 평균을 구하기위해서 총합을 구하는 반복문.
        {
            int cluster = labels[i]; // 몇번째 중심점인지를 가져오는 변수
                                     // i번째 데이터가 몇번째 중심점에있는지를 cluster(군집)에 초기화함.
                                     // 해당 군집(중심점)에 몇개가 있는지를 계산하기위한것.!
            newCentroids[cluster].x += data[i].x; // 각 중심점의 x좌표의 총합을 구하는것.(누적)
            newCentroids[cluster].y += data[i].y; // 각 중심점의 y좌표의 총합을 구하는것.(누적)
            counts[cluster]++; // 각 중심점의 데이터의 갯수가 몇개인지를 확인하는 변수.
        }

        for (int i = 0; i < K; i++) 
        {
            if (counts[i] > 0) { // 해당 군집에 속한 데이터가 1개 이상 있을 경우만 실행
                newCentroids[i].x /= counts[i]; // x 좌표 총합을 데이터 개수로 나누어 평균 x 좌표 계산
                newCentroids[i].y /= counts[i]; // y 좌표 총합을 데이터 개수로 나누어 평균 y 좌표 계산
            }

            // 이전 중심점(랜덤)과 새로운 중심점(평균)을 비교해서 바뀌었는지 확인
            if (centroids[i].x != newCentroids[i].x || centroids[i].y != newCentroids[i].y) {
                changed = 1; // 중심점이 바뀌었으면 changed 값을 1로 설정해서 do-while 반복 계속되게 함
            }

            centroids[i] = newCentroids[i]; // 기존 중심점을 새로운 중심점으로 업데이트
        }
        if (!changed)  //마지막 반복일때 counts를 finalCounts에 초기화( 결과를 프린트 할때 필요)
        {
            for (int i = 0; i < K; i++) 
            {
                finalCounts[i] = counts[i];
            }
        }

    } while (changed); // 중심점에 변화가 없을 때까지 계속 반복

    printf("\n\n\t\t 최종 중심점들:\n\n");
    for (int i = 0; i < K; i++) 
    {
        printf("중심점 %d: (%.2f, %.2f)\n", i, centroids[i].x, centroids[i].y);
    }

    printf("\n\n\t\t각 중심점에 속한 데이터 개수:\n\n");
    for (int i = 0; i < K; i++) 
    {
        printf("군집 %d: %d개\n", i, finalCounts[i]);
    }
    printf("\n\n\t\t처음 10개 데이터와 군집 정보:\n\n"); 
    for (int i = 0; i < 100; i++) 
    {
        printf("데이터 %d: (%.2f, %.2f) -> 군집 %d\n", i, data[i].x, data[i].y, labels[i]);
    }
	return 0;
}