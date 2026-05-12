#include <iostream>
#include <cstdio>
#include <cstring>
#include <thread>
#include <chrono>
using namespace std;

#define locat_copper 0x0/*铜*/
#define locat_iron 0x1  /*铁*/
#define locat_md 0x0    /*机械钻头*/
#define locat_pd 0x1    /*气动钻头*/
//-------------------------------------------
struct item//物品
{
    char name[20];//物品名称
    int count;//物品数量
    int hard;//物品硬度
};

struct block//方块
{
    char name[20];//建筑名称
    int num;//建筑数量
    int ex;//挖掘等级或品质级别
    int fast;//速度
};
//------------------------------------------
struct item item_all[0x2]=
{
    [0x0]={.name="铜",.count=0x0,.hard=0x1},
    [0x1]={.name="铁",.count=0x0,.hard=0x2}
};

struct block block_all[0x2]=
{
    [0x0]={.name="机械钻头",.num=0x0,.ex=0x1,.fast=0x1},
    [0x1]={.name="气动钻头",.num=0x0,.ex=0x2,.fast=0x2}
};
//------------------------------------------
void minecopper()
{
    item_all[locat_copper].count+=1+block_all[locat_md].fast*block_all[locat_md].num/item_all[locat_copper].hard+block_all[locat_pd].fast*block_all[locat_pd].num/item_all[locat_copper].hard;
}

void mineiron()
{
    item_all[locat_iron].count+=block_all[locat_pd].fast*block_all[locat_pd].num/item_all[locat_iron].hard;
}

void buymd()
{
    if(item_all[locat_copper].count>=10)
    {
        block_all[locat_md].num+=1;
        item_all[locat_copper].count-=10;
        cout << "购买成功" << endl;
    }
    else
    {
        cout << "购买失败" << endl;
    }
}

void buypd()
{
    if(item_all[locat_copper].count>=30)
    {
        block_all[locat_pd].num+=1;
        item_all[locat_copper].count-=30;
        cout << "购买成功" << endl;
    }
    else
    {
        cout << "购买失败" << endl;
    }
}

void clean()
{
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
//------------------------------------------
int main()
{
    while(1)
    {
        clean();
        cout << "铜：" <<item_all[locat_copper].count <<endl;
        cout << "铁：" <<item_all[locat_iron].count <<endl;
        cout << "[1]采集铜矿" <<endl << "[2]采集铁矿" <<endl << "[3]购买机械钻头" <<endl << "[4]购买气动钻头" <<endl << "[5]退出游戏" <<endl;
        int op;
        cin >> op;
        if(op==1)
        {
            this_thread::sleep_for(chrono::milliseconds(500));
            minecopper();
            cout << "采集成功" << endl;
        }
        else if(op==2)
        {
            this_thread::sleep_for(chrono::milliseconds(500));
            mineiron();
            cout << "采集成功" << endl;
        }
        else if(op==3)
        {
            buymd();
        }
        else if(op==4)
        {
            buypd();
        }
        else
        {
            exit(0);
        }
    }
    return 0;
}
