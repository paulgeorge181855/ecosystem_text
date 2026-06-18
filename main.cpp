#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

#define ROWS 25
#define COLS 50

enum State { EMPTY, GRASS, RABBIT, FOX };

void SetColor(int c)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// ================= WORLD =================
class World
{
private:
    State cur[ROWS][COLS];
    State next[ROWS][COLS];
    int age[ROWS][COLS];

public:
    World()
    {
        srand((unsigned)time(NULL));
        clear();
    }

    void clear()
    {
        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
            {
                cur[i][j] = EMPTY;
                next[i][j] = EMPTY;
                age[i][j] = 0;
            }
    }

    void setCell(int x, int y, State s)
    {
        if (x >= 0 && x < ROWS && y >= 0 && y < COLS)
        {
            cur[x][y] = s;
            age[x][y] = 0;
        }
    }

    void fillRandom()
    {
        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
            {
                cur[i][j] =
                    (rand() % 100 < 60) ? EMPTY :
                    (rand() % 3 == 0) ? GRASS :
                    (rand() % 3 == 1) ? RABBIT : FOX;

                age[i][j] = rand() % 10;
            }
    }

    bool valid(int x, int y)
    {
        return x >= 0 && x < ROWS && y >= 0 && y < COLS;
    }

    int count(int x, int y, State s)
    {
        int c = 0;
        for (int dx = -1; dx <= 1; dx++)
            for (int dy = -1; dy <= 1; dy++)
            {
                int nx = x + dx;
                int ny = y + dy;
                if (valid(nx, ny) && cur[nx][ny] == s)
                    c++;
            }
        return c;
    }

    // ================= CORE UPDATE（稳定生态核心） =================
    void update()
    {
        int rabbitCount = 0, foxCount = 0, grassCount = 0;

        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
            {
                if (cur[i][j] == RABBIT) rabbitCount++;
                if (cur[i][j] == FOX) foxCount++;
                if (cur[i][j] == GRASS) grassCount++;
            }

        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
                next[i][j] = EMPTY;

        for (int i = 0; i < ROWS; i++)
        {
            for (int j = 0; j < COLS; j++)
            {
                State cell = cur[i][j];

                int g = count(i, j, GRASS);
                int r = count(i, j, RABBIT);

                // ================= GRASS =================
                if (cell == GRASS)
                {
                    next[i][j] = GRASS;

                    if (rand() % 100 < 10)
                    {
                        int nx = i + rand() % 3 - 1;
                        int ny = j + rand() % 3 - 1;
                        if (valid(nx, ny))
                            next[nx][ny] = GRASS;
                    }

                    if (age[i][j]++ > 150 && rand() % 100 < 3)
                        next[i][j] = EMPTY;
                }

                // ================= RABBIT =================
                else if (cell == RABBIT)
                {
                    age[i][j]++;

                    // 死亡（年龄 + 压力）
                    if (age[i][j] > 120 || (rand() % 100 < 3))
                    {
                        next[i][j] = EMPTY;
                        continue;
                    }

                    // 捕食
                    if (count(i, j, FOX) > 1 && rand() % 100 < 10)
                    {
                        next[i][j] = EMPTY;
                        continue;
                    }

                    // ?核心稳定公式（重点）
                    int birthRate =
                        30
                        + g * 4
                        - r * 2
                        - foxCount * 2;

                    // ??防灭绝
                    if (rabbitCount < 30) birthRate += 25;
                    if (rabbitCount < 15) birthRate += 30;

                    if (birthRate < 5) birthRate = 5;
                    if (birthRate > 60) birthRate = 60;

                    next[i][j] = RABBIT;

                    if (rand() % 100 < birthRate)
                    {
                        int nx = i + rand() % 3 - 1;
                        int ny = j + rand() % 3 - 1;
                        if (valid(nx, ny))
                            next[nx][ny] = RABBIT;
                    }
                }

                // ================= FOX =================
                else if (cell == FOX)
                {
                    age[i][j]++;

                    if (age[i][j] > 100 || (rand() % 100 < 5))
                    {
                        next[i][j] = EMPTY;
                        continue;
                    }

                    int birthRate =
                        18
                        + r * 4
                        - foxCount * 2;

                    if (foxCount < 10) birthRate += 25;
                    if (foxCount < 5) birthRate += 30;

                    if (birthRate < 3) birthRate = 3;
                    if (birthRate > 50) birthRate = 50;

                    next[i][j] = FOX;

                    if (rand() % 100 < birthRate)
                    {
                        int nx = i + rand() % 3 - 1;
                        int ny = j + rand() % 3 - 1;
                        if (valid(nx, ny))
                            next[nx][ny] = FOX;
                    }
                }

                // ================= EMPTY =================
                else
                {
                    if (grassCount < 100)
                    {
                        if (rand() % 1000 < 20)
                            next[i][j] = GRASS;
                    }
                    else
                    {
                        if (rand() % 1000 < 8)
                            next[i][j] = GRASS;
                    }
                }
            }
        }

        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
            {
                cur[i][j] = next[i][j];
            }
    }

    // ================= DISPLAY =================
    void display()
    {
        system("cls");

        cout << "╔════════════════════════════╗\n";
        cout << "║     ECO SIMULATION        ║\n";
        cout << "║  ■草 ●兔 ▲狐 □空         ║\n";
        cout << "╚════════════════════════════╝\n\n";

        for (int i = 0; i < ROWS; i++)
        {
            for (int j = 0; j < COLS; j++)
            {
                switch (cur[i][j])
                {
                case EMPTY:  SetColor(7); cout << "□ "; break;
                case GRASS:  SetColor(2); cout << "■ "; break;
                case RABBIT: SetColor(14); cout << "● "; break;
                case FOX:    SetColor(12); cout << "▲ "; break;
                }
            }
            cout << "\n";
        }

        SetColor(7);
    }

    void stats()
    {
        int g = 0, r = 0, f = 0;

        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
            {
                if (cur[i][j] == GRASS) g++;
                if (cur[i][j] == RABBIT) r++;
                if (cur[i][j] == FOX) f++;
            }

        cout << "\n草: " << g << " 兔: " << r << " 狐: " << f << "\n";
    }
};

// ================= UI（不改你的结构） =================
class Scene
{
private:
    World world;
    int step = 0;

public:
    void menu()
    {
        cout << "\n===== MENU =====\n";
        cout << "1 编辑地图\n";
        cout << "2 随机生成\n";
        cout << "3 运行模拟\n";
        cout << "4 退出\n";
        cout << "选择: ";
    }

    void edit()
    {
        while (true)
        {
            world.display();
            cout << "\n输入 x y type(0空 1草 2兔 3狐) -1退出: ";

            int x;
            cin >> x;
            if (x == -1) break;

            int y, t;
            cin >> y >> t;

            world.setCell(x, y, (State)t);
        }
    }

    void runSim()
    {
        while (true)
        {
            world.display();
            world.stats();

            cout << "\nStep: " << step << "\n";
            cout << "[1]下一步 [2]退出: ";

            int op;
            cin >> op;

            if (op == 1)
            {
                world.update();
                step++;
            }
            else break;
        }
    }

    void run()
    {
        while (true)
        {
            menu();
            int op;
            cin >> op;

            if (op == 1) edit();
            else if (op == 2) world.fillRandom();
            else if (op == 3) runSim();
            else break;
        }
    }
};
int main()
{
    Scene s;
    s.run();
    return 0;
}