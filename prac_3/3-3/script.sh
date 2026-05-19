#!/bin/bash

gcc -Wall -Wextra -o task task.c

./task server &
SERVER_PID=$!

sleep 1

./task client

wait $SERVER_PID