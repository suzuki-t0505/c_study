# C言語勉強用

## ファイルのコンパイルと実行方法

```bash
docker compose run --rm c gcc Cのファイル -o コンパイル後のファイル名 && コンパイル後のファイルパス
docker compose run --rm c gcc hello.c -o hello && ./hello
```
