#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>

void ShowLocalTime(struct tm*);

int main(void) {
  time_t current_unix_time;
  // UNIX時間
  time(&current_unix_time);
  printf("unix = %d\n", current_unix_time);

  struct tm* local_time = localtime(&current_unix_time);
  ShowLocalTime(local_time);
  printf("===========================\n");
  ShowLocalTime(local_time);
  printf("===========================\n");

  // 指定した時刻で作成する
  struct tm make_time;
  make_time.tm_year = 2026 - 1900;
  make_time.tm_mon = 11 - 1;
  make_time.tm_mday = 11;
  make_time.tm_hour = 23;
  make_time.tm_min = 59;
  make_time.tm_sec = 59;

  mktime(&make_time);

  ShowLocalTime(&make_time);
  return 0;
}

void ShowLocalTime(struct tm* local_time) {
  // printf("%d\n", local_time);
  // char * wdays[] = { "日", "月", "火", "水", "木", "金", "土" };
  // printf("%d年", local_time -> tm_year + 1900);
  // printf("%02d月", local_time -> tm_mon + 1);
  // printf("%02d日", local_time -> tm_mday);
  // printf("（%s）", wdays[local_time -> tm_wday]);
  // printf("%02d時", local_time -> tm_hour);
  // printf("%02d分", local_time -> tm_min);
  // printf("%02d秒\n", local_time -> tm_sec);
  char buf[128];
  printf("sizeof(buf) = %d\n", sizeof(buf));
  strftime(buf, sizeof(buf), "%Y年%m月%d日 %H:%M:%S %a %Z/%z", local_time);
  printf("%s\n", buf);
}