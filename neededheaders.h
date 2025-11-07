#include <iostream>
#include <thread>
#include <chrono>
#include <algorithm>
#include <random>
#include <limits>
#include <utility>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <conio.h>      // for _getch() — handles single key press
#include <windows.h>    // for system("cls")
#include <fstream>

#include "Game.h"
#include "leaderboard.h"
#include "player.h"

#ifdef _WIN32
#include <windows.h>
#define sleep_for_ms(x) Sleep(x)
#else
#include <unistd.h>
#define sleep_for_ms(x) usleep((x) * 1000)
#endif

using namespace std;