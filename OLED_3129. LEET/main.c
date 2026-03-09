#include <avr/io.h>
#include <util/delay.h>
#include <string.h>

#include "OLED.h"
#include "I2C.h"

#define MOD 1000000007
#define MAX 10
#define ARRMAX 10

long dp[MAX][MAX][2];

int zero_count, one_count, limit;
int arr[ARRMAX];

/* ---------- DP ALGORITHM ---------- */

int numberOfStableArrays(int zero, int one, int limit)
{
    memset(dp,0,sizeof(dp));

    dp[0][0][0]=1;
    dp[0][0][1]=1;

    for(int z=0;z<=zero;z++)
    {
        for(int o=0;o<=one;o++)
        {
            for(int k=1;k<=limit && z+k<=zero;k++)
            {
                dp[z+k][o][0]=(dp[z+k][o][0]+dp[z][o][1])%MOD;
            }

            for(int k=1;k<=limit && o+k<=one;k++)
            {
                dp[z][o+k][1]=(dp[z][o+k][1]+dp[z][o][0])%MOD;
            }
        }
    }

    return (dp[zero][one][0]+dp[zero][one][1])%MOD;
}

/* ---------- DRAW BLOCK ---------- */

void draw_block(uint8_t x,uint8_t y,uint8_t bit)
{
    for(uint8_t i=0;i<8;i++)
    {
        for(uint8_t j=0;j<8;j++)
        {
            if(bit==0)
            {
                oled_pixel(x+i,y+j); // filled square
            }
            else
            {
                if(i==0 || i==7 || j==0 || j==7)
                    oled_pixel(x+i,y+j); // hollow border
                else
                    oled_pixel_clear(x+i,y+j);
            }
        }
    }
}

/* ---------- SHOW ARRAY ---------- */

void show_array(int len)
{
    oled_clear();

    for(int i=0;i<len;i++)
    {
        draw_block(i*10,20,arr[i]);
    }

    oled_update();

    _delay_ms(1200);
}

/* ---------- VALID CHECK ---------- */

int valid(int pos)
{
    int count=1;

    for(int i=pos-1;i>=0;i--)
    {
        if(arr[i]==arr[pos])
            count++;
        else
            break;
    }

    return count<=limit;
}

/* ---------- GENERATE ARRAYS ---------- */

void generate(int pos,int z,int o)
{
    if(z>zero_count || o>one_count)
        return;

    if(pos==zero_count+one_count)
    {
        show_array(pos);
        return;
    }

    arr[pos]=0;
    if(valid(pos))
        generate(pos+1,z+1,o);

    arr[pos]=1;
    if(valid(pos))
        generate(pos+1,z,o+1);
}

/* ---------- MAIN ---------- */

int main(void)
{
    zero_count=3;
    one_count=3;
    limit=2;

    i2c_init();
    oled_init();
    oled_clear();

    int total=numberOfStableArrays(zero_count,one_count,limit);

    _delay_ms(2000);

    generate(0,0,0);

    while(1);
}