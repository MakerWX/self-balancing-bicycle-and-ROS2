#ifndef _menu_h
#define _menu_h

#include "common_headfile.h"


typedef enum Menu_type{

    list_menu,                      
    data_menu,                                          
    func_menu,
    special,

}Menu_type;                          

typedef enum Show_type{

    normal_show,                     
    data_show,                                        

}Show_type;                         

typedef enum Data_type{

    data_float_show = 0,                //float
    data_int16_show = 1,                //int16
    data_uint32_show = 2,               //uint32
    data_int_show = 3,                  //int
    data_disshow = 4,                   //NULL
}Data_type;                         

 

typedef enum {
    SPEED_PARAMS,        
    PID_PARAMS,          
    DATA_CATEGORY_COUNT 
} DataCategory;

 
typedef struct {
    void *data_ptr;
    Data_type data_type;
    const char *name;
    void *add_step;    
    uint8 num;            
    uint8 decimal;       
} CustomData;

typedef struct MainMenu                              
{ 
    
    struct MainMenu *head;                           
    struct MainMenu *up;                             
    struct MainMenu *down;                           
    struct MainMenu *enter;                          

    Menu_type type;                                  

    int stage;                                       
    int order;                                       

    char *name;                                      

    union content{
        CustomData *data_items;  
        void    (*imageshow)();   
        void    (*function)(); 
    }content;
    DataCategory data_class;

}MainMenu, *PMainMenu;


extern int run_sign;
extern int show;
extern int low_row;
extern int mid_row;
extern int high_row;
 
void Menu_Init(void);
void Menu_Enter(void);
void Menu_Back(void);
void Menu_Up(void);
void Menu_Down(void);
void Menu_Show(void);
void Menu_single_Init(PMainMenu self,PMainMenu head ,PMainMenu up, PMainMenu down, PMainMenu enter, char *name, 
    Menu_type type, int stage, int order);
void Key_operation(void);
void Key_test(int *temp);
void Common_Show(void);
void Stop();

#endif