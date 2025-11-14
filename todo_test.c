#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
  int id;
  char title[256];
  struct tm date;
  bool completed;
  struct tm completed_date;
} task;

void CreateDateTime(char*, struct tm*);
void CreateDateTimeStr(char*, int, struct tm*);

void CreateTask(task*, int);
void CompltedTask(task*);
void ShowTask(task*);

int main(void) {
  bool app_status = true;
  int command_value;
  task* tasks_pointer = NULL;
  int task_size = 0;

  while (app_status)
  {
    printf("操作にあった番号を半角数字で入力してください。\n");
    printf("0: 終了\n");
    printf("1: タスクの追加\n");
    printf("2: タスクの確認\n");
    printf("3: タスクの完了登録\n");

    if (scanf("%d", &command_value) != 1) break;

    switch (command_value)
    {
      case 0:
        app_status = false;
        break;

      case 1:
        task new_task;
        CreateTask(&new_task, task_size + 1);
        tasks_pointer = realloc(tasks_pointer, sizeof(task) * (task_size + 1));
        tasks_pointer[task_size++] = new_task;
        break;

      case 2:
        if (task_size == 0) {
          printf("登録されているタスクがありません。\n\n");
          break;
        }
        int i = 0;
        for(i = 0; i < task_size; i++) {
          ShowTask(&tasks_pointer[i]);
        }
        break;

      case 3:
        if (task_size == 0) {
          printf("登録されているタスクがありません。\n\n");
          break;
        }
        int id;
        printf("タスクのidを入力してください：\n");
        if (scanf("%d", &id) != 1) break;
        if (id > 0 && id <= task_size) {
          CompltedTask(&tasks_pointer[id - 1]);
          ShowTask(&tasks_pointer[id - 1]);
        }
        break;
      
      default:
        break;
    }
  }

  free(tasks_pointer);
  printf("終了します。\n");
  return 0;
}

void CreateTask(task* new_task, int id) {
  char date[256];
  printf("タスク完了予定日を例に沿って入力してください（例 20250320）：");
  scanf("%s", date);

  CreateDateTime(date, &new_task->date);
  printf("タスクのタイトルを入力してください：");
  scanf("%s", new_task->title);

  new_task->id = id;
  new_task->completed = false;

  ShowTask(new_task);
}

void CompltedTask(task* task) {
  task->completed = true;
  time_t current_unix_time;
  time(&current_unix_time);
  task->completed_date = *localtime(&current_unix_time);
}

void ShowTask(task* task) {
  char datetime_str[256];
  CreateDateTimeStr(datetime_str, sizeof(datetime_str), &task->date);
  printf("=========== id：%d ===========\n", task->id);
  printf("タスク名：%s\t",  task->title);
  printf("完了予定日：%s\t", datetime_str);
  printf("タスクの状態：%s\t", task->completed ? "完了" : "未完了");
  if (task->completed == true) {
    char completed_datetime_str[256];
    CreateDateTimeStr(completed_datetime_str, sizeof(completed_datetime_str), &task->completed_date);
    printf("完了日：%s\t", completed_datetime_str);
  }

  printf("\n\n");
}

void CreateDateTime(char* date, struct tm* datetime) {
  char str_year[5];
  strncpy(str_year, date, 4);
  int year;
  year = atoi(str_year);

  char str_month[3];
  strncpy(str_month, date+4, 2);
  int month;
  month = atoi(str_month);

  char str_day[3];
  strncpy(str_day, date+6, 2);
  int day;
  day = atoi(str_day);

  datetime->tm_year = year - 1900;
  datetime->tm_mon = month - 1;
  datetime->tm_mday = day;
  datetime->tm_hour = 23;
  datetime->tm_min = 59;
  datetime->tm_sec = 59;
  datetime->tm_wday = 1;
  mktime(datetime);
}

void CreateDateTimeStr(char* buf, int size, struct tm* datetime) {
  strftime(buf, size, "%Y/%m/%d", datetime);
}
