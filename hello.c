#include <stdio.h>

void show(char*, int, int*);

int main(void) {
  int min, max, sum;
  printf("最小値と最大値を,区切りで入力してください。例：100,200：\n");
  scanf("%d,%d", &min, &max);
  sum = (min + max) * (max - min + 1) / 2;
  printf("%d〜%dの合計は%dです。\n", min, max, sum);

  int values[] = { 1, 2, 3, 4, 5 };

  // for(int i = 0; i < sizeof(values); i++) {
  //   printf("%d\n", values[i]);
  // }

  int* valuesPointer = &values[1];

  *valuesPointer = 333;
  printf("values[1] = %d\n", values[1]);

  printf("sizeof = %d\n", sizeof(values) / sizeof(values[0]));

  int* pointer = &max;
  printf("max = %d\n\n", *pointer);

  show("min", min, &min);

  printf("%d\n\n", min);

  return 0;
}

void show(char* name, int value, int* pointer) {
  printf("%sは%d, 大きさは%dbyte, pointer=%d\n", name, value, pointer);
  *pointer = 500;
}