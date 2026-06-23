#!/bin/bash
set -e
./tests/test_command_parser.sh
./tests/test_command_queue.sh
./tests/test_gui_protocol.sh
./tests/test_server_bootstrap.sh
./tests/test_server_stability.sh
printf '\n\033[0;32mAll server test suites passed.\033[0m\n'
