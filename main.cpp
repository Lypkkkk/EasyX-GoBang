#include <iostream>
#include <cstring>
#include <conio.h>
#include <graphics.h>
using namespace std;

#pragma comment(lib, "Winmm.lib")

const int BOARD_SIZE = 18;//棋盘大小 18 * 18
const int GRID_SIZE = 30;//方格子的大小 30 *30
const int MARGIN = 50;  //棋盘的边距

//计算窗口大小
const int WINDOW_WIDTH = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE;
const int WINDOW_HEIGHT = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE;

const int BUTTON_WIDTH = 192;   //按钮宽度
const int BUTTON_HEIGHT = 75;   //按钮高度

bool running = true;            //主循环
bool is_game_started = false;   //游戏开始

//约定，1为小黑子、2为白子
int board[18][18];
int flag;

//判断胜负的方法
int isWin(int x, int y)
{
    int dir_x[8] = { 1,-1,0,0 , 1, 1, -1, -1 };
    int dir_y[8] = { 0,0,1,-1 , 1, -1, -1, 1 };
    for (int i = 0; i < 8; i++)
    {
        int x1 = x, y1 = y;
        int count = 1;
        int j = 0;
        while (j < 5)
        {
            x1 += dir_x[i];
            y1 += dir_y[i];
            if (x1 >= 0 && x1 < 19 && y1 >= 0 && y1 < 19 && board[x1][y1] == flag)
            {
                count++;
            }
            else if (count == 5)
                return 1;
            else
                break;
            j++;
        }
    }
    return 0;
}


class Button
{
public:
    //按钮要有：绘制区域、图片路径(悬停时，按下时，闲置时)
    //希望创建按钮对象时，加载相应图片
    Button(RECT rect, LPCTSTR path_img_idle, LPCTSTR path_img_hovered, LPCTSTR path_img_pushed)
    {
        region = rect;

        loadimage(&img_idle, path_img_idle);
        loadimage(&img_hovered, path_img_hovered);
        loadimage(&img_pushed, path_img_pushed);
    }

    ~Button() = default;

    //事件处理方法（反应键鼠信息）
    void ProcessEvent(const ExMessage& msg)
    {
        switch (msg.message)
        {
        case WM_MOUSEMOVE:
            if (status == Status::Idle && CheckCursorHit(msg.x, msg.y))
                status = Status::Hovered;
            else if (status == Status::Hovered && !CheckCursorHit(msg.x, msg.y))
                status = Status::Idle;
            break;
        case WM_LBUTTONDOWN:
            if (CheckCursorHit(msg.x, msg.y))
                status = Status::Pshued;
            break;
        case WM_LBUTTONUP:
            if (status == Status::Pshued)
                OnClick();
            break;
        default:
            break;
        }
    }

    //绘制渲染方法
    void Draw()
    {
        switch (status)
        {
        case Status::Idle:
            putimage(region.left, region.top, &img_idle);
            break;
        case Status::Hovered:
            putimage(region.left, region.top, &img_hovered);
            break;
        case Status::Pshued:
            putimage(region.left, region.top, &img_pushed);
            break;
        }
    }

protected:
    virtual void OnClick() = 0;

private:
    //检测光标是否在按钮范围内
    bool CheckCursorHit(int x, int y)
    {
        return x >= region.left && x <= region.right && y >= region.top && y < region.bottom;
    }

private:
    //设置枚举：表示按钮的状态
    enum class Status
    {
        Idle = 0,
        Hovered,
        Pshued
    };

private:
    //应该具备哪些属性？（矩形区域、存储图片的变量）
    RECT region;        //局域
    IMAGE img_idle;     //闲置时
    IMAGE img_hovered;  //悬停时
    IMAGE img_pushed;   //按下时
    Status status = Status::Idle;

};

// 开始游戏按钮
class StatusGameButton : public Button
{
public:
    StatusGameButton(RECT rect, LPCTSTR path_img_idle, LPCTSTR path_img_hovered, LPCTSTR path_img_pushed)
        : Button(rect, path_img_idle, path_img_hovered, path_img_pushed) {
    }

    ~StatusGameButton() = default;

protected:
    void OnClick()
    {
        is_game_started = true;

        mciSendString(_T("close bgm_1"), NULL, 0, NULL);
        mciSendString(_T("play bgm_2 repeat from 0"), NULL, 0, NULL);

        //mciSendString(_T("play bgm repeat from 0"), NULL, 0, NULL);
        //初始化游戏
        flag = 1;
        for (int i = 0; i < 18; i++)
        {
            for (int j = 0; j < 18; j++)
            {
                board[i][j] = 0;
            }
        }
    }
};

class QuitGameButton : public Button
{
public:
    QuitGameButton(RECT rect, LPCTSTR path_img_idle, LPCTSTR path_img_hovered, LPCTSTR path_img_pushed)
        : Button(rect, path_img_idle, path_img_hovered, path_img_pushed) {
    }

    ~QuitGameButton() = default;

protected:
    void OnClick()
    {
        running = false;
    }
};

//绘制五子棋棋盘
void gameView_ShowBoard() {
    setbkcolor(RGB(238, 203, 173));//设置棋盘颜色为浅黄色
    //设置线的颜色和样式
    setlinecolor(BLACK);//设为黑色
    setlinestyle(PS_SOLID, 1);//实线， 线的宽度

    //绘制横线
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        int y = MARGIN + i * GRID_SIZE;
        line(MARGIN, y, MARGIN + (BOARD_SIZE - 1) * GRID_SIZE, y);
    }

    //绘制竖线
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        int x = MARGIN + i * GRID_SIZE;
        line(x, MARGIN, x, MARGIN + (BOARD_SIZE - 1) * GRID_SIZE);
    }

    //绘制棋子
    for (int i = 0; i < 18; i++)
    {
        for (int j = 0; j < 18; j++)
        {
            if (board[i][j] == 1)
            {
                setfillcolor(BLACK);
                fillcircle(MARGIN + j * GRID_SIZE, MARGIN + i * GRID_SIZE, 15);
            }
            else if (board[i][j] == 2)
            {
                setfillcolor(WHITE);
                fillcircle(MARGIN + j * GRID_SIZE, MARGIN + i * GRID_SIZE, 15);
            }
        }
    }
}

//绘制提示信息
void DrawTipText(int flag)
{
    static TCHAR str[64];
    if (flag == 1)
    {
        _stprintf_s(str, _T("当前棋子类型为:小黑子！"));
        settextcolor(BLACK);
        outtextxy(0, 0, str);
        setfillcolor(BLACK);
        fillcircle(220, 25, 15);
    }
    else
    {
        _stprintf_s(str, _T("当前棋子类型为:白子"));
        settextcolor(BLACK);
        outtextxy(0, 0, str);
        setfillcolor(WHITE);
        fillcircle(220, 25, 15);
    }
}

// 绘制提示圆点
void DrawHint(int x, int y)
{
    setfillcolor(RED);
    fillcircle(x, y, 6);
}

int main()
{
    initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);

    //加载音频
    mciSendString(_T("open mus/click_1.wav alias put"), NULL, 0, NULL);
	mciSendString(_T("open mus/click_2.wav alias hovered"), NULL, 0, NULL);
	mciSendString(_T("open mus/Letter.mp3 alias bgm_1"), NULL, 0, NULL);
	mciSendString(_T("open mus/Galaxy.mp3 alias bgm_2"), NULL, 0, NULL);

    //相关变量
    int is_winner = 0;
    ExMessage msg;
	int x = 10, y = 10;

    //  创建按钮
    RECT region_btn_start_game, region_btn_quit_game;
    region_btn_start_game.left = (WINDOW_WIDTH - BUTTON_WIDTH) / 2;
    region_btn_start_game.right = region_btn_start_game.left + BUTTON_WIDTH;
    region_btn_start_game.top = 250;
    region_btn_start_game.bottom = region_btn_start_game.top + BUTTON_HEIGHT;

    region_btn_quit_game.left = (WINDOW_WIDTH - BUTTON_WIDTH) / 2;
    region_btn_quit_game.right = region_btn_quit_game.left + BUTTON_WIDTH;
    region_btn_quit_game.top = 370;
    region_btn_quit_game.bottom = region_btn_quit_game.top + BUTTON_HEIGHT;

    StatusGameButton btn_start_game = StatusGameButton(region_btn_start_game,
        _T("img/ui_start_idle.png"), _T("img/ui_start_hovered.png"), _T("img/ui_start_pushed.png"));
    QuitGameButton btn_quit_game = QuitGameButton(region_btn_quit_game,
        _T("img/ui_quit_idle.png"), _T("img/ui_quit_hovered.png"), _T("img/ui_quit_pushed.png"));

    mciSendString(_T("play bgm_1 repeat from 0"), NULL, 0, NULL);

    BeginBatchDraw();

    while (running) //主循环
    {
        DWORD start_time = GetTickCount();

        //事件处理
        while (peekmessage(&msg))
        {
            if (is_game_started)
                switch (msg.message)
                {
                case WM_MOUSEMOVE:
                    if (msg.x > 35 && msg.x < 575 && msg.y > 35 && msg.y < 575)
                    {
                        int x_1 = msg.x;
                        int y_2 = msg.y;

                        int index_x = (int)(x_1 - MARGIN + GRID_SIZE / 2.0) / 30;
                        int index_y = (int)(y_2 - MARGIN + GRID_SIZE / 2.0) / 30;

                        if (board[index_y][index_x] == 0)
                        {
							x = MARGIN + index_x * GRID_SIZE;
							y = MARGIN + index_y * GRID_SIZE;                             
                        }
                    }

                    break;
                case WM_LBUTTONUP:
                    if (msg.x > 35 && msg.x < 575 && msg.y > 35 && msg.y < 575)
                    {
                        int x = msg.x;
                        int y = msg.y;

                        int index_x = (int)(x - MARGIN + GRID_SIZE / 2.0) / 30;
                        int index_y = (int)(y - MARGIN + GRID_SIZE / 2.0) / 30;

                        if (board[index_y][index_x] == 0)
                        {
                            board[index_y][index_x] = flag;
                            mciSendString(_T("play put from 0"), NULL, 0, NULL);
                            is_winner = isWin(index_y, index_x);
                            if (flag == 1)
                                flag = 2;
                            else
                                flag = 1;
                        }
                    }
                }
            else
            {
                btn_start_game.ProcessEvent(msg);
                btn_quit_game.ProcessEvent(msg);
            }
        }

        cleardevice();
        //渲染部分:
        if (!is_game_started)
        {
            gameView_ShowBoard();
            btn_start_game.Draw();
            btn_quit_game.Draw();
        }
        else
        { 
            DrawHint(x, y);
            gameView_ShowBoard();           
            DrawTipText(flag);
        }

        FlushBatchDraw();

        if (is_winner)
        {
            switch (flag)
            {
            case 2:
                MessageBox(GetHWnd(), _T("恭喜小黑子获胜"), _T("游戏结束"), MB_OK);
                is_game_started = false;
                return 0;
                break;
            case 1:
                MessageBox(GetHWnd(), _T("白子获胜"), _T("游戏结束"), MB_OK);
                is_game_started = false;
                return 0;
                break;
            }
        }

        DWORD end_time = GetTickCount();
        DWORD deltal_time = end_time - start_time;
        if (end_time - start_time < 1000 / 144)
        {
            Sleep(1000 / 144 - deltal_time);
        }
    }

    system("pause");

    EndBatchDraw();

    return 0;
}