#!/bin/bash

read -p "请输入本次提交说明：" COMMIT_MSG

export http_proxy=http://127.0.0.1:7890
export https_proxy=http://127.0.0.1:7890

git add .
git commit -m "$COMMIT_MSG"
git push -u origin master:main

echo "推送成功！"
read -s -n 1