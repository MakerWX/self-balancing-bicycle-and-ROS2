#include "menu.h"


/************************************************************************
  Copyright (C), 2024 , ASTA ASC.
  File name:      menu.c
  Author: CANG_HAI  Version:  1.70    Date: 2024/10/13
  Description:      此文件为，菜单功能的c文件，主要完成对于菜单相关操作的实现，
                    需要用到menu的头文件，以及display相关文件，
                    如果需要flash存储则需要flash相关文件
                    p.s. 此文件基于逐飞库
                    // 用于详细说明此程序文件完成的主要功能，与其他模块
                    // 或函数的接口，输出值、取值范围、含义及参数间的控
                    // 制、顺序、独立或依赖等关系
  Others:           接近小成
  Function List:    1.Menu_Init()       菜单初始化
                    2.Menu_Enter()      确定键操作
                    3.Menu_Back()       返回键操作
                    4.Menu_up()         上升键操作
                    5.Menu_Down()       下降键操作
                    6.Menu_Show()       显示的主函数
                    7.Key_operation()   按钮操作函数
                    
  History:  0.10    建立了第一代菜单代码。还有很多补充的内容
                    菜单的初始化，数值调节，数组的投入使用
            1.00    完善菜单初版
            1.50    成功实现菜单在tft的基本变化
            1.51    基本实现菜单的查阅（缺少flash读写部分，以及部分范化过程）
            1.60    成功实现预期效果，现在进行美化等操作
            1.70    字体大小通用通换
**************************************************************************/

#include "menu.h"


#define DEBUG (4)
int16 add_mode[5] = {1,1,1,1,1};
float add_float[5] = {100.0,10.0,1.0,0.1,0.01};
int16 add_int16[5] = {10000,1000,100,10,1};
uint32 add_uint32[5] = {10000,1000,100,10,1};
int add_int[5] = {10000,1000,100,10,1};

/**************** 数据分类配置 ****************/

/*----------- 速度控制参数 -----------*/
#define MODE_PARAMS_LEN 3

CustomData mode_params[MODE_PARAMS_LEN] = {
    {&server_err,         data_float_show, "Servo_err",     add_float, 3,2},
    {&mechanical_angle,   data_float_show, "mid_angle",     add_float, 3,2},
    {&active_angle,       data_float_show, "active_angle",  add_float, 3,2},
};

/*----------- PID控制参数 ----------*/
#define PID_PARAMS_LEN 12

CustomData pid_params[PID_PARAMS_LEN] = {
    //roll角速度环
    {&P_gyro_x.kp,        data_float_show, "Roll_gyro KP",   add_float, 3,2},
    {&P_gyro_x.ki,        data_float_show, "Roll_gyro KI",   add_float, 3,2},
    {&P_gyro_x.kd,        data_float_show, "Roll_gyro KD",   add_float, 3,2},
    //roll角度环
    {&P_angle_x.kp,       data_float_show, "Roll_angle KP",  add_float, 3,2},
    {&P_angle_x.ki,       data_float_show, "Roll_angle KI",  add_float, 3,2},
    {&P_angle_x.kd,       data_float_show, "Roll_angle KD",  add_float, 3,2},
    //roll速度环
    {&P_speed.kp,         data_float_show, "Roll_speed KP",  add_float, 3,2},
    {&P_speed.ki,         data_float_show, "Roll_speed KI",  add_float, 3,2},
    
    //舵机融合环
    {&P_servo_balance.kp, data_float_show, "Ser_bal KP",     add_float, 3,2},
    {&P_servo_balance.kd, data_float_show, "Ser_bal KD",     add_float, 3,2},
    //舵机转向环
    {&P_servo.kp,         data_float_show, "Dir KP",         add_float, 3,2},
    {&P_servo.kd,         data_float_show, "Dir KD",         add_float, 3,2},


};

/**************** 分类索引 ****************/
CustomData *category_data[DATA_CATEGORY_COUNT] = {
    mode_params,
    pid_params,
};

const int category_size[DATA_CATEGORY_COUNT] = {
        MODE_PARAMS_LEN,
        PID_PARAMS_LEN,
};

//add_***   ***数据增量

CustomData *temp_data = NULL;
int temp_data_len = 0;





//int key_touch=0;
                    
Show_type show_mode = normal_show;                          //显示模式，0 普通菜单|1 数据|2 图像|……
Data_type data_mode = data_disshow;                         //数据显示模式 0 float| 1 int16 | 2 uint8 | 3 int |
short image_mode = 0;                                       //多图像模式 0 不显示 | 后面就是第n个图像
                    
int Change_Data_Mode = FALSE;                               //更改数据模式标志
short data_cursor = 0;                                      //数据界面的游标
short data_digit = 0;                                       //增减数据的位数 p.s. 后续可能会想把这两个数据合并在一个结构体内

int run_sign = 0;                                           //0为不跑
int show = 1;                                               //1为显示

// 创建所有菜单节点（静态分配示例）
MainMenu menuItems[32]; // 根据实际数量调整
PMainMenu Now_Menu;                                         //目前的多级菜单



void Stop()
{
    if(car_state == balance_state )
    {
        car_state = stop_state;
    }
}

void Remote()
{
    if(car_state == stop_state )
    {
        car_state = remote_state;
    }
    else if(car_state == remote_state )
    {
        car_state = stop_state;
    }
}

void Run()
{
    if(car_state == stop_state )
    {
        car_state = balance_state;
    }
    else if(car_state == balance_state )
    {
        car_state = stop_state;
    }
}

void Write_data_0()
{
    flash_buffer_write();
}

void Read_data_0()
{
    flash_buffer_read();
}

void Menu_Init(void)
{
    // 临时索引变量简化初始化
    int idx = 0;

    /**************** 第0层：主菜单 ****************/
    //0
    MainMenu* mainMenu = &menuItems[idx++];
    mainMenu->head = NULL;
    mainMenu->up = NULL;
    mainMenu->down = NULL;
    mainMenu->enter = &menuItems[1]; // 指向第一个子菜单
    mainMenu->type = list_menu;
    mainMenu->stage = 0;
    mainMenu->order = 0;
    mainMenu->name = "MainMenu";

    /**************** 第1层：主菜单的子菜单 ****************/
    // DataList 菜单1
    MainMenu* dataList = &menuItems[idx++];
    dataList->head = mainMenu;
    dataList->up = NULL; // 最后一个同级菜单
    dataList->down = &menuItems[2];
    dataList->enter = &menuItems[4]; // 数据子菜单
    dataList->type = list_menu;
    dataList->stage = 1;
    dataList->order = 0;
    dataList->name = "DataList";

    // RUN 功能菜单2
    MainMenu* runMenu = &menuItems[idx++];
    runMenu->head = mainMenu;
    runMenu->up = dataList;
    runMenu->down = &menuItems[3];
    runMenu->enter = NULL;
    runMenu->type = func_menu;
    runMenu->stage = 1;
    runMenu->order = 1;
    runMenu->name = "BALANCE";
    runMenu->content.function = Run; // 需要实现

    // REMOTE 功能菜单3
    MainMenu* remoteMenu = &menuItems[idx++];
    remoteMenu->head = mainMenu;
    remoteMenu->up = runMenu;
    remoteMenu->down = NULL;
    remoteMenu->enter = NULL;
    remoteMenu->type = func_menu;
    remoteMenu->stage = 1;
    remoteMenu->order = 2;
    remoteMenu->name = "REMOTE";
    remoteMenu->content.function = Remote; // 需要实现


    /**************** 第2层：数据菜单的子菜单 ****************/
    // PID 数据菜单4
    MainMenu* pidData = &menuItems[idx++];
    // Speed 数据菜单5
    MainMenu* speedData = &menuItems[idx++];



    pidData->head = dataList;
    pidData->up = NULL;
    pidData->down = speedData;
    pidData->type = data_menu;
    pidData->stage = 2;
    pidData->order = 0;
    pidData->name = "PID";
    pidData->content.data_items = pid_params;
    pidData->data_class = PID_PARAMS;

    speedData->head = dataList;
    speedData->up = pidData;
    speedData->down = &menuItems[6];
    speedData->type = data_menu;
    speedData->stage = 2;
    speedData->order = 1;
    speedData->name = "Mode";
    speedData->content.data_items = mode_params;
    speedData->data_class = MODE_PARAMS;


    // WRITE 功能菜单6
    MainMenu* writeFlash = &menuItems[idx++];
    // READ 功能菜单7
    MainMenu* readFlash = &menuItems[idx++];
    writeFlash->head = dataList;
    writeFlash->up = speedData;
    writeFlash->down = readFlash;
    writeFlash->enter = NULL;
    writeFlash->type = func_menu;
    writeFlash->stage = 2;
    writeFlash->order = 2;
    writeFlash->name = "WRITE";
    writeFlash->content.function = Write_data_0;


    readFlash->head = dataList;
    readFlash->up = writeFlash;
    readFlash->down = NULL; // 环形链表尾部
    readFlash->enter = NULL;
    readFlash->type = func_menu;
    readFlash->stage = 2;
    readFlash->order = 3;
    readFlash->name = "READ";
    readFlash->content.function = Read_data_0;


//    return mainMenu;
    Now_Menu = &menuItems[0];
}

void Menu_Enter()                                       //确定键操作
{
    switch (Now_Menu->enter->type)                      //依据菜单下级的显示类别进行操作
    {
    case list_menu:                                     //下级菜单为普通菜单就进入
        Now_Menu = Now_Menu->enter;
        break;
    case data_menu:                                     //data需要分情况
        switch (show_mode)                              //依据当前显示模式分类
        {
        case normal_show:                               //正常菜单显示，则是在data_search目录下有 float,int16,uint32,int,write
        {
            show_mode = data_show;
            temp_data = Now_Menu->enter->content.data_items;
            temp_data_len = category_size[Now_Menu->enter->data_class];
        }break;
        case data_menu:                                 //数据显示模式，按确定则进入编辑模式
        {
            if(Change_Data_Mode == FALSE)               //没进入编辑则进入编辑
            {
                Change_Data_Mode = TRUE;
                data_digit = 2;
            }
            else                                        //进入编辑，则开始移位来进行编辑
            {
                data_digit = (data_digit+1)% 5;
            }
        }break;
        default:
            break;
        }
        break;
    case func_menu:
    {
        if (Now_Menu->enter->content.function != NULL)
        {
            Now_Menu->enter->content.function();
        }
    }break;
    default:
        break;
    }

}

void Menu_Back()                                //返回键操作
{
    switch (show_mode)                          //依据显示模式进行分类
    {
    case normal_show:                                //在正常显示菜单，则只需要返回上级
    {
        if(Now_Menu->head != NULL)
            Now_Menu = Now_Menu->head;
    }
        break;
    case data_show:                                  //数据显示模式需要讨论
    {
        if(Change_Data_Mode==TRUE)              //在编辑模式，退出编辑模式
        {
            Change_Data_Mode = FALSE;
            data_digit=0;
            break;
        }
        else
        {
            show_mode = normal_show;
            data_cursor = 0;
        }
//        if(data_mode != data_disshow)           //不在编辑模式，退出数据查看，返回上级菜单
//        {
//            data_mode = data_disshow;
//
//            break;
//        }
    }
        break;
    default:
        break;
    }
}

void Menu_Up()                                  //上升键操作
{

    switch (show_mode)                          //依据菜单显示模式进行操作
    {
    case normal_show:                                //正常模式，就对菜单下级条目进行切换
    {
        if(Now_Menu->enter->order >= ENTRIES/2 )    //过下面的条目做居中处理（目前没用）
        {
            display_clear();
        }
        show_string(0,(Now_Menu->enter->order+1),"  ");
        if(Now_Menu->enter->up  == NULL)
        {
            while(Now_Menu->enter->down != NULL)
            {
                Now_Menu->enter = Now_Menu->enter->down;
            }
        }
        else
        {
            Now_Menu->enter = Now_Menu->enter->up;
        }
    }
        break;
    case data_show:                                  //数据模式
    {

        if(Change_Data_Mode)                    //编辑模式，对于该数位进行减少操作
        {
            if(data_cursor > ENTRIES/2)
            {
                display_clear();
            }
            else
            {
                show_string(0,(Now_Menu->enter->order+1),"  ");
            }
            if(temp_data!=NULL)
            {
                CustomData  *temp_data_1 = temp_data+data_cursor;
                switch(temp_data_1->data_type)
                {
                    case data_float_show:
                    {
                        *((float *)temp_data_1->data_ptr) +=  *((float *)temp_data_1->add_step+data_digit);
                        break;
                    }
                    case data_int16_show:
                    {
                        *((int16 *)temp_data_1->data_ptr) +=  *((int16 *)temp_data_1->add_step+data_digit);
                        break;
                    }
                    case data_int_show:
                    {
                        *((int *)temp_data_1->data_ptr) +=  *((int *)temp_data_1->add_step+data_digit);
                        break;
                    }
                    case data_uint32_show:
                    {

                        *((uint32 *)temp_data_1->data_ptr) +=  *((uint32 *)temp_data_1->add_step+data_digit);   
                        break;
                    }
                    case data_disshow:
                    {
                        break;
                    }
                }
//                *(temp_data_1->data_ptr) -=  *(temp_data_1->add_step+data_digit);
            }

        }
        else                                    //不在编辑模式，则是对选择的数进行更改
        {
            display_clear();
            data_cursor = (data_cursor+temp_data_len-1)%temp_data_len;
            //            for(int i =1;i<ENTRIES;i++)
//                show_string(0,i,"  ");
//            switch (data_mode)
//            {
//            case data_float_show:
//            data_cursor = (data_cursor+data_size[data_float_show]-1)%(data_size[data_float_show]);
//                break;
//            case data_int16_show:
//            data_cursor = (data_cursor+data_size[data_int16_show]-1)%(data_size[data_int16_show]);
//                break;
//            case data_uint32_show:
//            data_cursor = (data_cursor+data_size[data_uint32_show]-1)%(data_size[data_uint32_show]);
//                break;
//            case data_int_show:
//            data_cursor = (data_cursor+data_size[data_int_show]-1)%(data_size[data_int_show]);
//                break;
//            default:
//                break;

//            }
        }
     
    }break;
    default:
        break;
    }

}

void Menu_Down()                                //下降键操作(说明同上)
{

    switch (show_mode)                          //依据菜单显示模式进行操作
    {
    case normal_show:                                //正常模式，就对菜单下级条目进行切换
    {
        if(Now_Menu->enter->order >= ENTRIES/2 )    //过下面的条目做居中处理（目前没用）
        {
            display_clear();
        }
        show_string(0,(Now_Menu->enter->order+1),"  ");
        if(Now_Menu->enter->down  == NULL)
        {
            while(Now_Menu->enter->up!=NULL)
            {
                Now_Menu->enter = Now_Menu->enter->up;
            }
        }
        else
        {
            Now_Menu->enter = Now_Menu->enter->down;
        }

    }
        break;
    case data_show:                                  //数据模式
    {
        if(Change_Data_Mode)                    //编辑模式，对于该数位进行减少操作
        {
            display_clear();
            if(temp_data!=NULL)
            {
                CustomData  *temp_data_1 = temp_data+data_cursor;
                switch(temp_data_1->data_type)
                {
                    case data_float_show:
                    {
                        *((float *)temp_data_1->data_ptr) -=  *((float *)temp_data_1->add_step+data_digit);
                        break;
                    }
                    case data_int16_show:
                    {
                        *((int16 *)temp_data_1->data_ptr) -=  *((int16 *)temp_data_1->add_step+data_digit);
                        break;
                    }
                    case data_int_show:
                    {
                        *((int *)temp_data_1->data_ptr) -=  *((int *)temp_data_1->add_step+data_digit);
                        break;
                    }
                    case data_uint32_show:
                    {
                        if(*((uint32 *)temp_data_1->data_ptr) > *((uint32 *)temp_data_1->add_step+data_digit))
                            *((uint32 *)temp_data_1->data_ptr) -=  *((uint32 *)temp_data_1->add_step+data_digit);
                        break;
                    }
                    case data_disshow:
                    {
                        break;
                    }

                }
            }
        }
        else                                    //不在编辑模式，则是对选择的数进行更改
        {
            display_clear();
            data_cursor = (data_cursor+temp_data_len+1)%temp_data_len;
        }
    }break;

    default:
        break;
    }

}

void Menu_ShowSub()                             //显示下级菜单目
{

    PMainMenu temp_sub;                         //中间菜单结构体
    int i = 1;
    show_string(0,0,Now_Menu->name);
    temp_sub = Now_Menu->enter;
    if(Now_Menu->enter->order > ENTRIES/2 )    //过下面的条目做居中处理（目前没用）
    {
        show_string(0,ENTRIES/2+1,"->");
        for(i=0;i<ENTRIES/2;i++)
            temp_sub = temp_sub->up;
        i=1;
        while(i <= ENTRIES && temp_sub != NULL)
        {
            show_string(ENTY_START*FONT_W,i,temp_sub->name);
            temp_sub = temp_sub->down;
            i++;
        }
    }
    else                                        //正常显示
    {
        show_string(0,(temp_sub->order+1),"->");
        while(temp_sub->up!=NULL)
        {
            temp_sub = temp_sub->up;
        }
        while(i <= ENTRIES && temp_sub != NULL)
        {
            show_string(ENTY_START*FONT_W, i, temp_sub->name);
            temp_sub = temp_sub->down;
            i++;
        }
    }
}

void Menu_ShowData() {
    int start_index = 0;   // 起始显示索引
    int end_index = 0;     // 结束显示索引
    int max_entries = ENTRIES; // 最大显示条目数（根据屏幕空间定义）
    int total_items = temp_data_len; // 当前数据组的总项数


    // 标题显示当前数据组类型（可选）
    show_string(0, 0, Now_Menu->enter->name);
    // 编辑模式下显示当前步长
    if (Change_Data_Mode)
    {
        switch (temp_data[data_cursor].data_type) {
            case data_float_show:
                show_float(12*FONT_W, 0, *( (float*)temp_data[data_cursor].add_step + data_digit ), 3, 2);
                break;
            case data_int16_show:
                show_int(12*FONT_W, 0, *( (int16*)temp_data[data_cursor].add_step + data_digit ), 5);
                break;
            case data_uint32_show:
                show_int(12*FONT_W, 0, *( (uint32*)temp_data[data_cursor].add_step + data_digit ), 5);
                break;
            case data_int_show:
                show_int(12*FONT_W, 0, *( (int*)temp_data[data_cursor].add_step + data_digit ), 5);
                break;
            default:
                break;
        }
    }

    // 确定显示范围（居中逻辑）
    if (data_cursor > max_entries/2)
    {
        start_index = (data_cursor - max_entries/2 + total_items) % total_items;
        end_index = start_index + max_entries;
        if (end_index > total_items) end_index = total_items;
    }
    else
    {
        start_index = 0;
        end_index = MIN(max_entries,total_items);
    }
    // 遍历显示范围内的数据项
    for (int i = start_index; i < end_index; i++)
    {
        int display_row = i - start_index + 1; // 显示行号（从第1行开始）

        // 高亮当前选中项
        if (i == data_cursor)
        {
            show_string(0, display_row, "->");
        }

        // 显示数据名称
        show_string(ENTY_START*FONT_W, display_row, temp_data[i].name);

        // 根据数据类型显示值
        switch (temp_data[i].data_type)
        {
            case data_float_show: {
                float value = *( (float*)temp_data[i].data_ptr );
                show_float(DATA_START*FONT_W, display_row, value, temp_data[i].num, temp_data[i].decimal);
                break;
            }
            case data_int16_show: {
                int16 value = *( (int16*)temp_data[i].data_ptr );
                show_int(DATA_START*FONT_W, display_row, value, temp_data[i].num);
                break;
            }
            case data_uint32_show: {
                uint32 value = *( (uint32*)temp_data[i].data_ptr );
                show_int(DATA_START*FONT_W, display_row, value, temp_data[i].num);
                break;
            }
            case data_int_show: {
                int value = *( (int*)temp_data[i].data_ptr );
                show_int(DATA_START*FONT_W, display_row, value, temp_data[i].num);
                break;
            }
            default:
                break;
        }
    }
}



void Menu_Show()                                //显示键操作
{
    switch(show_mode)                           //依据显示模式进行显示
    {
        case normal_show:
        Menu_ShowSub();
        Common_Show();
            break;
        case data_show:
        Menu_ShowData();
            break;

        if((Now_Menu->enter->order!=3 || Now_Menu->enter->stage!=2))
            Common_Show();
        else
            break;
    }
}
//用于显示变量信息
int low_row = 110;
int mid_row = 65;
int high_row = 35;
void Common_Show(void)
{
    // ips200_set_color(RGB565_RED,RGB565_BLACK);
    if(car_state == balance_state)
        show_string(17*FONT_W, 0, "Bal"); 
    else if(car_state == stop_state)
        show_string(17*FONT_W, 0, "Stop"); 
    else if(car_state == remote_state)
        show_string(17*FONT_W, 0, "Remote"); 
    show_string(0, 7, "Pit:"); show_float(5*FONT_W,7,eulerAngle.pitch,3,2);
    show_string(0, 8, "Yaw:"); show_float(5*FONT_W,8,eulerAngle.yaw,3,2);
    show_string(0, 9, "Rol:"); show_float(5*FONT_W,9,eulerAngle.roll,3,2);
    show_string(0, 10, "new:"); show_float(5*FONT_W,10,P_speed.out+eulerAngle.roll-mechanical_angle-active_angle*(servo_angle-90),3,2);
    
    show_string(13*FONT_W, 7, "M1_speed:"); show_int(24*FONT_W,7,EncoderA_counts,3);
    show_string(13*FONT_W, 8, "M1_pwm:");   show_int(24*FONT_W,8,MotorA_speed,4);
    show_string(13*FONT_W, 9, "M2_speed:"); show_int(24*FONT_W,9,EncoderB_counts,3);
    show_string(13*FONT_W, 10, "M2_pwm:");  show_int(24*FONT_W,10,MotorB_speed,4);
    show_string(13*FONT_W, 11, "Servo:");  show_int(24*FONT_W,11,servo_angle,4);

}

void Key_operation()                            //配合KEY.h使用
{
    if(key_press_state[KEY_1]==1)
    {
        display_clear();
        Menu_Back();
        // printf("Key1\r\n");
        key_clear_state(KEY_1);
        key_press_state[KEY_1]=0;
    }
    else if(key_press_state[KEY_2]==1)
    {
        display_clear();
        Menu_Enter();
        // printf("Key2\r\n");
        key_clear_state(KEY_2);
        key_press_state[KEY_2]=0;
    }
    else if(key_press_state[KEY_3]==1)
    {
        Menu_Up();
        key_clear_state(KEY_3);
        // printf("Key3\r\n");
        key_press_state[KEY_3]=0;
    }
    else if(key_press_state[KEY_4]==1)
    {
        Menu_Down();
        key_clear_state(KEY_4);
        // printf("Key4\r\n");
        key_press_state[KEY_4]=0;
    }
}
