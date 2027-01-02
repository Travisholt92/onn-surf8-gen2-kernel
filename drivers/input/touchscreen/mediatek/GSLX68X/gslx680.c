/*
 * Sileadinc GSLX68X touch panel, main file
 *
 * From carlitros900/CUBE-kernel-U1005 (commit 196468a4ac38),
 * reduced to the parts that the stock Onn Surf 8 Gen 2 kernel contains.
 * Without gesture, proximity and monitor code, without items.ini.
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/delay.h>
#include <linux/i2c.h>
#include <linux/input.h>
#include <linux/slab.h>
#include <linux/gpio.h>
#include <linux/sched.h>
#include <linux/kthread.h>
#include <linux/bitops.h>
#include <linux/kernel.h>
#include <linux/byteorder/generic.h>

#include <linux/interrupt.h>
#include <linux/time.h>
#include <linux/timer.h>

#include <linux/proc_fs.h>
#include <linux/uaccess.h>
#include <linux/jiffies.h>

#include <linux/dma-mapping.h>
#include <linux/device.h>
#include <linux/cdev.h>
#include <linux/fs.h>
#include <linux/kobject.h>
#include <linux/string.h>
#include <linux/sysfs.h>
#include <linux/stat.h>
#include <linux/of_irq.h>

#include <uapi/linux/sched/types.h>

#include "tpd.h"
#include "mtk_boot_common.h"

#include "gslx680_config.h"

//#define GSL_DEBUG
#define GSLX680_NAME	"gsl1680"
#define GSLX680_ADDR	0x40
#define MAX_FINGERS	  	10
#define MAX_CONTACTS	10
#define DMA_TRANS_LEN	0x20
#define SMBUS_TRANS_LEN	0x01
#define GSL_PAGE_REG		0xf0

#define TP_POWER "vtouch"

extern unsigned int DISP_GetScreenHeight(void);
extern unsigned int DISP_GetScreenWidth(void);

int TOUCH_IRQ;
static u8 int_type = 0;

#define GSL_CONFIG_PROC_FILE "gsl_config"
#define CONFIG_LEN 31
static char gsl_read[CONFIG_LEN];
static u8 gsl_data_proc[8] = {0};
static u8 gsl_proc_flag = 0;

unsigned int *PTR_GSL_CONFIG_DATA_ID;
const struct fw_data *PTR_FW;
char name_tp_mode[64];
char *NAME_TP;
unsigned int TP_SOURCE_LEN;

int KEY_NUM;
int TP_NUM;
int LED_PIN;
int (*PTR_TPD_KEYS_DIM_LOCAL)[4];

TP_PROJECT_DATA *PTR_TP_PROJECT_DATA;

static int tpd_flag = 0;
static int tpd_halt=0;
static char eint_flag = 0;
extern struct tpd_device *tpd;
static struct i2c_client *i2c_client = NULL;
static struct task_struct *thread = NULL;

struct mutex pen_mutex;
//spinlock_t spin_locked;
static int GSL_Adjust_Freq(struct i2c_client *client)
{
	// u32 int mode = 0;
	//u64 time_freq,time_start,time_end;
	static u32 cpu_start, cpu_end, ret,real_time;
	u8 buf[4];
	struct timeval time_start,time_end;
	printk("gsl pen test\n");
		buf[3] = 0x01;
		buf[2] = 0xfe;
		buf[1] = 0x02;
		buf[0] = 0x00;
		i2c_smbus_write_i2c_block_data(client,0xf0,4,buf);
		buf[3] = 0x00;
		buf[2] = 0x00;
		buf[1] = 0x00;
		buf[0] = 0x00;
		i2c_smbus_write_i2c_block_data(client,0x0c,4,buf);
		buf[3] = 0x01;
		buf[2] = 0xfe;
		buf[1] = 0x02;
		buf[0] = 0x00;
		i2c_smbus_write_i2c_block_data(client,0xf0,4,buf);
		buf[3] = 0xff;
		buf[2] = 0xff;
		buf[1] = 0xff;
		buf[0] = 0xff;
		i2c_smbus_write_i2c_block_data(client,0x04,4,buf);
		buf[3] = 0x01;
		buf[2] = 0xfe;
		buf[1] = 0x02;
		buf[0] = 0x00;
		i2c_smbus_write_i2c_block_data(client,0xf0,4,buf);
		buf[3] = 0x00;
		buf[2] = 0x00;
		buf[1] = 0x00;
		buf[0] = 0x09;
		i2c_smbus_write_i2c_block_data(client,0x08,4,buf);

		//spin_lock(&spin_locked);
		mutex_lock(&pen_mutex);
		mdelay(200);
		buf[3] = 0x01;
		buf[2] = 0xfe;
		buf[1] = 0x02;
		buf[0] = 0x00;
		i2c_smbus_write_i2c_block_data(client, 0xf0, 4, buf);
		i2c_smbus_read_i2c_block_data(client, 0, 4, buf);
		i2c_smbus_read_i2c_block_data(client, 0, 4, buf);
		cpu_start = (buf[3]<<24) + (buf[2]<<16) + (buf[1]<<8) + buf[0];
 		do_gettimeofday(&time_start);
		//spin_unlock(&spin_locked);
		mutex_unlock(&pen_mutex);
		// start count time
		mdelay(1200);

		//spin_lock(&spin_locked);
		mutex_lock(&pen_mutex);
		buf[3] = 0x01;
		buf[2] = 0xfe;
		buf[1] = 0x02;
		buf[0] = 0x00;
		i2c_smbus_write_i2c_block_data(client, 0xf0, 4, buf);
		i2c_smbus_read_i2c_block_data(client, 0, 4, buf);
		i2c_smbus_read_i2c_block_data(client, 0, 4, buf);
		cpu_end = (buf[3]<<24) + (buf[2]<<16) + (buf[1]<<8) + buf[0];
		do_gettimeofday(&time_end);
		//spin_unlock(&spin_locked);
		mutex_unlock(&pen_mutex);
		real_time = ((time_end.tv_sec-time_start.tv_sec)*10000+(time_end.tv_usec-time_start.tv_usec)/100);
		if(real_time > 10000){ // 1 s 以上
			ret = (u32)((cpu_start - cpu_end )*100/ real_time)*0x1000/9245;
			//芯片计数器计算出来的时间0x1000/9245为换算系数
			if(ret >= 0x1000/2 && ret <= 0x1000*2){//频率偏差应该不会太大
				buf[3] = 0x00;
				buf[2] = 0x00;
				buf[1] = 0x00;
				buf[0] = 0x03;
				i2c_smbus_write_i2c_block_data(client,0xf0,4,buf);
				buf[3] = (u8)((ret>>24)&0xff);
				buf[2] = (u8)((ret>>16)&0xff);
				buf[1] = (u8)((ret>>8)&0xff);
				buf[0] = (u8)(ret&0xff);
				i2c_smbus_write_i2c_block_data(client,0x7c,4,buf); //把校正结果写入
			}
			else{

				//矫正失败重新矫正
				return -1;
			}
		}
		return 0;
}

static u32 id_sign[MAX_CONTACTS+1] = {0};
static u8 id_state_flag[MAX_CONTACTS+1] = {0};
static u8 id_state_old_flag[MAX_CONTACTS+1] = {0};
static u16 x_old[MAX_CONTACTS+1] = {0};
static u16 y_old[MAX_CONTACTS+1] = {0};
static u16 x_new = 0;
static u16 y_new = 0;

#define GSL_SEPERATE
static u8 gsl_seperate_type = 0;
//static u8 light_sleep_flag = 0; //@ add 20140505

static DECLARE_WAIT_QUEUE_HEAD(waiter);

#ifdef GSL_DEBUG
#define print_info(fmt, args...)   \
        do{                              \
                printk(fmt, ##args);     \
        }while(0)
#else
#define print_info(fmt, args...)
#endif

#define TOUCH_LIGHT_CONTROL  1

static void startup_chip(struct i2c_client *client)
{
	char write_buf = 0x00;

	i2c_smbus_write_i2c_block_data(client, 0xe0, 1, &write_buf);

	gsl_DataInit(PTR_GSL_CONFIG_DATA_ID);

	msleep(10);
}

static void reset_chip(struct i2c_client *client)
{
	u8 write_buf[4]	= {0};
	u8 buf[4]	= {0};

	write_buf[0] = 0x88;
	i2c_smbus_write_i2c_block_data(client, 0xe0, 1, &write_buf[0]);
	msleep(20);

	write_buf[0] = 0x04;
	i2c_smbus_write_i2c_block_data(client, 0xe4, 1, &write_buf[0]);
	msleep(10);

	write_buf[0] = 0x00;
	write_buf[1] = 0x00;
	write_buf[2] = 0x00;
	write_buf[3] = 0x00;
	i2c_smbus_write_i2c_block_data(client, 0xbc, 4, write_buf);
	msleep(10);

    	//set vddio 1.8
	write_buf[0] = 0x00;
	write_buf[1] = 0x00;
	write_buf[2] = 0xfe;
	write_buf[3] = 0x01;
	i2c_smbus_write_i2c_block_data(client,0xf0,4,write_buf);
	buf[0] = 0x05;
	buf[1] = 0x00;
	buf[2] = 0x00;
	buf[3] = 0x80;
	i2c_smbus_write_i2c_block_data(client,0x78,4,buf);
	msleep(5);
}

static void clr_reg(struct i2c_client *client)
{
	char write_buf[4]	= {0};

	write_buf[0] = 0x88;
	i2c_smbus_write_i2c_block_data(client, 0xe0, 1, &write_buf[0]);
	msleep(20);

	write_buf[0] = 0x03;
	i2c_smbus_write_i2c_block_data(client, 0x80, 1, &write_buf[0]);
	msleep(5);

	write_buf[0] = 0x04;
	i2c_smbus_write_i2c_block_data(client, 0xe4, 1, &write_buf[0]);
	msleep(5);

	write_buf[0] = 0x00;
	i2c_smbus_write_i2c_block_data(client, 0xe0, 1, &write_buf[0]);
	msleep(20);
}

static void gsl_load_fw(struct i2c_client *client);

static void cfg_adjust(struct i2c_client *client)
{
	u8 read_buf[4]  = {0};

	printk("=============gsl_load_cfg_adjust check start==============\n");
	msleep(500);
	i2c_smbus_read_i2c_block_data(client,0xb8, sizeof(read_buf), read_buf);
    printk("fuc:cfg_adjust, b8: %x %x %x %x\n", read_buf[3], read_buf[2], read_buf[1], read_buf[0]);

	match_gsl_tp_id(read_buf); // gslx_config.c
        clr_reg(client);
		reset_chip(client);

		gsl_load_fw(client);
		startup_chip(client);
		reset_chip(client);
		startup_chip(client);
}

static void gsl_load_fw(struct i2c_client *client)
{
	unsigned char buf[SMBUS_TRANS_LEN*4] = {0};
	unsigned char reg = 0, send_flag = 1, cur = 0;

	unsigned int source_line = 0;
	unsigned int source_len ;
	const struct fw_data *ptr_fw;

	ptr_fw = PTR_FW;
	source_len = TP_SOURCE_LEN;

	printk("=============gsl_load_fw start==============\n");

	for (source_line = 0; source_line < source_len; source_line++)
	{
		if(1 == SMBUS_TRANS_LEN)
		{
			reg = ptr_fw[source_line].offset;
			memcpy(&buf[0], &ptr_fw[source_line].val, 4);
			i2c_smbus_write_i2c_block_data(client, reg, 4, buf);
		}
		else
		{
			/* init page trans, set the page val */
			if (GSL_PAGE_REG == ptr_fw[source_line].offset)
			{
				buf[0] = (char)(ptr_fw[source_line].val & 0x000000ff);
				i2c_smbus_write_i2c_block_data(client, GSL_PAGE_REG, 1, &buf[0]);
				send_flag = 1;
			}
			else
			{
				if (1 == send_flag % (SMBUS_TRANS_LEN < 0x08 ? SMBUS_TRANS_LEN : 0x08))
					reg = ptr_fw[source_line].offset;

				memcpy(&buf[cur], &ptr_fw[source_line].val, 4);
				cur += 4;

				if (0 == send_flag % (SMBUS_TRANS_LEN < 0x08 ? SMBUS_TRANS_LEN : 0x08))
				{
					i2c_smbus_write_i2c_block_data(client, reg, SMBUS_TRANS_LEN*4, buf);
					cur = 0;
				}

				send_flag++;

			}
		}
	}

	printk("=============gsl_load_fw end==============\n");

}

void get_gsl_seperate_type(struct i2c_client *client)
{

	u8 addr[4] = {0};
	u8 buf[4] = {0};
	u8 buf_first[4] = {0};
	u8 buf_second[4] = {0};
	int i = 0;

	addr[3] = 0x01;
	addr[2] = 0xfe;
	addr[1] = 0x04;
	addr[0] = 0x00;
	//config first
	i2c_smbus_write_i2c_block_data(client,0xf0,4,addr);
	buf[0] = 0x03;
	i2c_smbus_write_i2c_block_data(client,0x00,4,buf);

	i2c_smbus_write_i2c_block_data(client,0xf0,4,addr);
	buf[0] = 0x00;
	i2c_smbus_write_i2c_block_data(client,0x00,4,buf);

	i2c_smbus_write_i2c_block_data(client,0xf0,4,addr);
	buf[0] = 0x03;
	i2c_smbus_write_i2c_block_data(client,0x08,4,buf);
	//read first
	for(i=0;i<3;i++)
	{
		i2c_smbus_write_i2c_block_data(client,0xf0,4,addr);
		i2c_smbus_read_i2c_block_data(client,0x04,4,buf_first);
		i2c_smbus_read_i2c_block_data(client,0x04,4,buf_first);
	}
	printk("func gsl_seperate_type, buf_first = 0x%02x,0x%02x,0x%02x,0x%02x\n",buf_first[3],buf_first[2],buf_first[1],buf_first[0]);

	//config second
	i2c_smbus_write_i2c_block_data(client,0xf0,4,addr);
	buf[0] = 0x00;
	i2c_smbus_write_i2c_block_data(client,0x08,4,buf);
	//read second
	for(i=0;i<3;i++)
	{
		i2c_smbus_write_i2c_block_data(client,0xf0,4,addr);
		i2c_smbus_read_i2c_block_data(client,0x04,4,buf_second);
		i2c_smbus_read_i2c_block_data(client,0x04,4,buf_second);
	}
	printk("func gsl_seperate_type, buf_second = 0x%02x,0x%02x,0x%02x,0x%02x\n",buf_second[3],buf_second[2],buf_second[1],buf_second[0]);
	if((buf_first[0] == buf_second[0]) &&(buf_first[1] == buf_second[1]) &&(buf_first[2] == buf_second[2]) &&(buf_first[3] == buf_second[3]) )
		gsl_seperate_type = 0;//D
	else
		gsl_seperate_type = 1;//A

	printk("func gsl_seperate_type, gsl_seperate_type = %d \n",gsl_seperate_type);
}

static int test_i2c(struct i2c_client *client)
{
	char read_buf = 0;
	char write_buf = 0x12;
	int ret, rc = 1;

	ret = i2c_smbus_read_i2c_block_data( client, 0xf0, 1, &read_buf );
	if  (ret  < 0)
    		rc --;
	else
		printk("I read reg 0xf0 is %x\n", read_buf);

	msleep(2);
	ret = i2c_smbus_write_i2c_block_data( client, 0xf0, 1, &write_buf );
	if(ret  >=  0 )
		printk("I write reg 0xf0 0x12\n");

	msleep(2);
	ret = i2c_smbus_read_i2c_block_data( client, 0xf0, 1, &read_buf );
	if(ret <  0 )
		rc --;
	else
		printk("I read reg 0xf0 is 0x%x\n", read_buf);

	return rc;
}
static void init_chip_without_rst(struct i2c_client *client)
{
	int rc;
	clr_reg(client);
	reset_chip(client);
	gsl_load_fw(client);
	startup_chip(client);
	rc = GSL_Adjust_Freq(client);
	if(rc < 0){
		printk("-------------SL_Adjust_Freq error -------------------\n");
		GSL_Adjust_Freq(client);
	}

	reset_chip(client);
	startup_chip(client);
}

static int init_chip(struct i2c_client *client)
{
	int rc;

	tpd_gpio_output(GTP_RST_PORT, 0);
	msleep(20);
	tpd_gpio_output(GTP_RST_PORT, 1);
	msleep(20);
	rc = test_i2c(client);
	if(rc < 0){
		printk("------gslX680 test_i2c error------\n");
		return rc;
	}
	init_chip_without_rst(client);

	return 0;
}

static void check_mem_data(struct i2c_client *client)
{
	char read_buf[4]  = {0};

	msleep(30);
	i2c_smbus_read_i2c_block_data(client,0xb0, sizeof(read_buf), read_buf);

	if (read_buf[3] != 0x5a || read_buf[2] != 0x5a || read_buf[1] != 0x5a || read_buf[0] != 0x5a)
	{
		printk("#########check mem read 0xb0 = %x %x %x %x #########\n", read_buf[3], read_buf[2], read_buf[1], read_buf[0]);
		init_chip(client);
	}
}

static int char_to_int(char ch)
{
    if(ch>='0' && ch<='9')
        return (ch-'0');
    else
        return (ch-'a'+10);
}

static int gsl_config_read_proc(struct seq_file *m,void *v)
{
	char temp_data[5] = {0};
	unsigned int tmp=0;

	if('v'==gsl_read[0]&&'s'==gsl_read[1])
	{
		tmp=gsl_version_id();
		seq_printf(m,"version:%x\n",tmp);
	}
	else if('r'==gsl_read[0]&&'e'==gsl_read[1]){
		if('i'!=gsl_read[3]){
			i2c_smbus_write_i2c_block_data(i2c_client,0xf0,4,&gsl_data_proc[4]);
			if(gsl_data_proc[0] < 0x80)
				i2c_smbus_read_i2c_block_data(i2c_client,gsl_data_proc[0],4,temp_data);
			i2c_smbus_read_i2c_block_data(i2c_client,gsl_data_proc[0],4,temp_data);

			seq_printf(m,"offset : {0x%02x,0x",gsl_data_proc[0]);
			seq_printf(m,"%02x",temp_data[3]);
			seq_printf(m,"%02x",temp_data[2]);
			seq_printf(m,"%02x",temp_data[1]);
			seq_printf(m,"%02x};\n",temp_data[0]);
		}
	}
	return 0;
}
static ssize_t gsl_config_write_proc(struct file *file, const char *buffer, size_t count, loff_t *data)
{
	u8 buf[8] = {0};
	char temp_buf[CONFIG_LEN];
	char *path_buf;
	int tmp = 0;
	int tmp1 = 0;
	print_info("[tp-gsl][%s] \n",__func__);
	if(count > 512)
	{
		print_info("size not match [%d:%ld]\n", CONFIG_LEN, count);
        return -EFAULT;
	}
	path_buf=kzalloc(count,GFP_KERNEL);
	if(!path_buf)
	{
		printk("alloc path_buf memory error \n");
	}
	if(copy_from_user(path_buf, buffer, count))
	{
		print_info("copy from user fail\n");
		goto exit_write_proc_out;
	}
	memcpy(temp_buf,path_buf,(count<CONFIG_LEN?count:CONFIG_LEN));
	print_info("[tp-gsl][%s][%s]\n",__func__,temp_buf);

	buf[3]=char_to_int(temp_buf[14])<<4 | char_to_int(temp_buf[15]);
	buf[2]=char_to_int(temp_buf[16])<<4 | char_to_int(temp_buf[17]);
	buf[1]=char_to_int(temp_buf[18])<<4 | char_to_int(temp_buf[19]);
	buf[0]=char_to_int(temp_buf[20])<<4 | char_to_int(temp_buf[21]);

	buf[7]=char_to_int(temp_buf[5])<<4 | char_to_int(temp_buf[6]);
	buf[6]=char_to_int(temp_buf[7])<<4 | char_to_int(temp_buf[8]);
	buf[5]=char_to_int(temp_buf[9])<<4 | char_to_int(temp_buf[10]);
	buf[4]=char_to_int(temp_buf[11])<<4 | char_to_int(temp_buf[12]);
	if('v'==temp_buf[0]&& 's'==temp_buf[1])//version //vs
	{
		memcpy(gsl_read,temp_buf,4);
		printk("gsl version\n");
	}
	else if('s'==temp_buf[0]&& 't'==temp_buf[1])//start //st
	{
		gsl_proc_flag = 1;
		reset_chip(i2c_client);
	}
	else if('e'==temp_buf[0]&&'n'==temp_buf[1])//end //en
	{
		msleep(20);
		reset_chip(i2c_client);
		startup_chip(i2c_client);
		gsl_proc_flag = 0;
	}
	else if('r'==temp_buf[0]&&'e'==temp_buf[1])//read buf //
	{
		memcpy(gsl_read,temp_buf,4);
		memcpy(gsl_data_proc,buf,8);
	}
	else if('w'==temp_buf[0]&&'r'==temp_buf[1])//write buf
	{
		i2c_smbus_write_i2c_block_data(i2c_client,buf[4],4,buf);
	}
	else if('i'==temp_buf[0]&&'d'==temp_buf[1])//write id config //
	{
		tmp1=(buf[7]<<24)|(buf[6]<<16)|(buf[5]<<8)|buf[4];
		tmp=(buf[3]<<24)|(buf[2]<<16)|(buf[1]<<8)|buf[0];

		if(tmp1>=0 && tmp1<256) {

		PTR_GSL_CONFIG_DATA_ID[tmp1] = tmp;

		}
	}
exit_write_proc_out:
	kfree(path_buf);
	return count;
}

static int gsl_server_list_open(struct inode *inode,struct file *file)
{
	return single_open(file,gsl_config_read_proc,NULL);
}

static const struct file_operations gsl_seq_fops = {
	.open = gsl_server_list_open,
	.read = seq_read,
	.release = single_release,
	.write = gsl_config_write_proc,
	.owner = THIS_MODULE,
};

static void record_point(u16 x, u16 y , u8 id)
{
	u16 x_err =0;
	u16 y_err =0;

	id_sign[id]=id_sign[id]+1;

	if(id_sign[id]==1){
		x_old[id]=x;
		y_old[id]=y;
	}

	x = (x_old[id] + x)/2;
	y = (y_old[id] + y)/2;

	if(x>x_old[id]){
		x_err=x -x_old[id];
	}
	else{
		x_err=x_old[id]-x;
	}

	if(y>y_old[id]){
		y_err=y -y_old[id];
	}
	else{
		y_err=y_old[id]-y;
	}

	if( (x_err > 3 && y_err > 1) || (x_err > 1 && y_err > 3) ){
		x_new = x;     x_old[id] = x;
		y_new = y;     y_old[id] = y;
	}
	else{
		if(x_err > 3){
			x_new = x;     x_old[id] = x;
		}
		else
			x_new = x_old[id];
		if(y_err> 3){
			y_new = y;     y_old[id] = y;
		}
		else
			y_new = y_old[id];
	}

	if(id_sign[id]==1){
		x_new= x_old[id];
		y_new= y_old[id];
	}

}

void tpd_down( int id, int x, int y, int p)
{

	print_info("------tpd_down id: %d, x:%d, y:%d------ \n", id, x, y);

	control_input_orientation(&x, &y, DISP_GetScreenWidth(), DISP_GetScreenHeight()); // MID_devconfig_tp.c

	control_key_light(x, y); // gslx_config.c

	input_report_key(tpd->dev, BTN_TOUCH, 1);
	//input_report_abs(tpd->dev, ABS_MT_TOUCH_MAJOR, 1);
	input_report_abs(tpd->dev, ABS_MT_POSITION_X, x);
	input_report_abs(tpd->dev, ABS_MT_POSITION_Y, y);
	input_report_abs(tpd->dev, ABS_MT_TRACKING_ID, id);
	input_mt_sync(tpd->dev);

	if (FACTORY_BOOT == get_boot_mode()|| RECOVERY_BOOT == get_boot_mode())
	{
	}
}

// struct timer_list led_timer;

void tpd_up(void)
{
	print_info("------tpd_up------ \n");
	key_light_mod_timer(); //gslx_config.c

	input_report_key(tpd->dev, BTN_TOUCH, 0);
	input_mt_sync(tpd->dev);

	if (FACTORY_BOOT == get_boot_mode()|| RECOVERY_BOOT == get_boot_mode())
	{
	}
}

static void report_data_handle(void)
{
	char touch_data[MAX_FINGERS * 4 + 4] = {0};
	char buf[4] = {0};
	unsigned char id = 0;
	char point_num = 0;
	unsigned int x, y, temp_a, temp_b, i,tmp1;

	struct gsl_touch_info cinfo;

    if(gsl_proc_flag == 1)
        return;

	i2c_smbus_read_i2c_block_data(i2c_client, 0x80, 4, &touch_data[0]);
	point_num = touch_data[0];
	if(point_num > 0)
		i2c_smbus_read_i2c_block_data(i2c_client, 0x84, 8, &touch_data[4]);
	if(point_num > 2)
		i2c_smbus_read_i2c_block_data(i2c_client, 0x8c, 8, &touch_data[12]);
	if(point_num > 4)
		i2c_smbus_read_i2c_block_data(i2c_client, 0x94, 8, &touch_data[20]);
	if(point_num > 6)
		i2c_smbus_read_i2c_block_data(i2c_client, 0x9c, 8, &touch_data[28]);
	if(point_num > 8)
		i2c_smbus_read_i2c_block_data(i2c_client, 0xa4, 8, &touch_data[36]);

	cinfo.finger_num = point_num;
	print_info("tp-gsl  finger_num = %d\n",cinfo.finger_num);
	for(i = 0; i < (point_num < MAX_CONTACTS ? point_num : MAX_CONTACTS); i ++)
	{
		temp_a = touch_data[(i + 1) * 4 + 3] & 0x0f;
		temp_b = touch_data[(i + 1) * 4 + 2];
		cinfo.x[i] = temp_a << 8 |temp_b;
		temp_a = touch_data[(i + 1) * 4 + 1];
		temp_b = touch_data[(i + 1) * 4 + 0];
		cinfo.y[i] = temp_a << 8 |temp_b;
		print_info("tp-gsl  x = %d y = %d \n",cinfo.x[i],cinfo.y[i]);
	}
	cinfo.finger_num = (touch_data[3]<<24)|(touch_data[2]<<16)|
		(touch_data[1]<<8)|touch_data[0];
	gsl_alg_id_main(&cinfo);
	tmp1=gsl_mask_tiaoping();
	print_info("[tp-gsl] tmp1=%x\n",tmp1);
	if(tmp1>0&&tmp1<0xffffffff)
	{
		buf[0]=0xa;buf[1]=0;buf[2]=0;buf[3]=0;
		i2c_smbus_write_i2c_block_data(i2c_client,0xf0,4,buf);
		buf[0]=(u8)(tmp1 & 0xff);
		buf[1]=(u8)((tmp1>>8) & 0xff);
		buf[2]=(u8)((tmp1>>16) & 0xff);
		buf[3]=(u8)((tmp1>>24) & 0xff);
		print_info("tmp1=%08x,buf[0]=%02x,buf[1]=%02x,buf[2]=%02x,buf[3]=%02x\n",
			tmp1,buf[0],buf[1],buf[2],buf[3]);
		i2c_smbus_write_i2c_block_data(i2c_client,0x8,4,buf);
	}
	point_num = cinfo.finger_num;

	for(i = 1 ;i <= MAX_CONTACTS; i ++)
	{
		if(point_num == 0)
			id_sign[i] = 0;
		id_state_flag[i] = 0;
	}
	for(i = 0; i < (point_num < MAX_FINGERS ? point_num : MAX_FINGERS); i ++)
	{
		id = cinfo.id[i];
		x =  cinfo.x[i];
		y =  cinfo.y[i];

		if(1 <= id && id <= MAX_CONTACTS)
		{
			record_point(x, y , id);
			tpd_down(id, x_new, y_new, 10);
			id_state_flag[id] = 1;
		}
	}
	for(i = 1; i <= MAX_CONTACTS; i ++)
	{
		if( (0 == point_num) || ((0 != id_state_old_flag[i]) && (0 == id_state_flag[i])) )
		{
			id_sign[i]=0;
		}
		id_state_old_flag[i] = id_state_flag[i];
	}
	if(0 == point_num)
	{
		tpd_up();
	}
	input_sync(tpd->dev);
}

static int touch_event_handler(void *unused)
{
	struct sched_param param = { .sched_priority = 4 };
	sched_setscheduler(current, SCHED_RR, &param);

	do{
		set_current_state(TASK_INTERRUPTIBLE);
		wait_event_interruptible(waiter, tpd_flag != 0);
		tpd_flag = 0;
		TPD_DEBUG_SET_TIME;
		set_current_state(TASK_RUNNING);
		print_info("===touch_event_handler, task running===\n");

		eint_flag = 0;
		report_data_handle();

	} while (!kthread_should_stop());

	return 0;
}

static irqreturn_t tpd_eint_interrupt_handler(void)
{
	TPD_DEBUG_PRINT_INT;
	//printk("[TouchScreen] %s() start. \n", __func__);
	eint_flag = 1;
	tpd_flag=1;
	wake_up_interruptible(&waiter);
	return IRQ_HANDLED;
}

static int tpd_i2c_detect(struct i2c_client *client, struct i2c_board_info *info) {
	strcpy(info->type, TPD_DEVICE);
	return 0;
}

static int tpd_i2c_probe(struct i2c_client *client, const struct i2c_device_id *id) {
	int err = 0;
	int ret = 0;

	struct device_node *node;

	printk("[TouchScreen] %s() start. \n", __func__);;

	tpd_gpio_output(GTP_RST_PORT, 0);

		msleep(100);

	tpd_gpio_output(GTP_RST_PORT, 1);
	tpd_gpio_as_int(GTP_INT_PORT);
	msleep(50);

	//node = of_find_matching_node(NULL, touch_of_match);
	node = of_find_compatible_node(NULL, NULL, "mediatek,cap_touch");

	if (node) {
		TOUCH_IRQ = irq_of_parse_and_map(node, 0);
		ret = request_irq(TOUCH_IRQ,
				  (irq_handler_t)tpd_eint_interrupt_handler,
				  !int_type ? IRQF_TRIGGER_RISING :
				  IRQF_TRIGGER_FALLING,
				  "TOUCH_PANEL-eint", NULL);
		if (ret > 0) {
			ret = -1;
			printk("[TouchScreen] tpd request_irq IRQ LINE NOT AVAILABLE!.");
		}
	}

	get_gsl_seperate_type(client);
	//spin_lock_init(&spin_locked);
	mutex_init(&pen_mutex);
	i2c_client = client;
	i2c_client->addr = 0x80 >> 1;  // force i2c addresss 0x40
	//i2c_client->timing = 400;	//Paul@ added for i2c speed

	cfg_adjust(i2c_client);//

	ret = init_chip(i2c_client);
	if(ret < 0)
			return ret;

	check_mem_data(i2c_client);
	//#ifdef GSL915_TP_COMPATIBILITY

      //#endif

	tpd_load_status = 1; // load flag bit

/* line number of the stock file, it is part of the message below */
#line 1581
	thread = kthread_run(touch_event_handler, 0, TPD_DEVICE);
	if (IS_ERR(thread)) {
		err = PTR_ERR(thread);
		TPD_DMESG(TPD_DEVICE " failed to create kernel thread: %d\n", err);
	}

    proc_create(GSL_CONFIG_PROC_FILE,0666,NULL,&gsl_seq_fops);
    gsl_proc_flag = 0;

	printk("[TouchScreen] %s() End. \n", __func__);

	tpd_load_status = 1;

	return 0;
}

static int tpd_i2c_remove(struct i2c_client *client)
{
	printk("[TouchScreen] %s() start. \n", __func__);

	return 0;
}

static const struct i2c_device_id tpd_i2c_id[] = {{TPD_DEVICE,0},{}};
static unsigned short force[] = {0, 0x80, I2C_CLIENT_END, I2C_CLIENT_END};
static const unsigned short * const forces[] = { force, NULL };
static const struct of_device_id tpd_of_match[] = {
	{.compatible = "mediatek,cap_touch"},
	{},
};

struct i2c_driver tpd_i2c_driver = {
	.driver = {
		.name = TPD_DEVICE,
		.of_match_table = tpd_of_match,
		},
	.probe = tpd_i2c_probe,
	.remove = tpd_i2c_remove,
	.id_table = tpd_i2c_id,
	.address_list = (const unsigned short *) forces,
	.detect = tpd_i2c_detect,
};

int tpd_local_init(void)
{
	int ret = 0;

	printk("==tpd_local_init==\n");

	printk("[TouchScreen] %s() start. \n", __func__);

	items_config_tp(); //gslx_config.c
	tp_list_config(); //gslx_config.c

	ret = tpd_hwPowerControl(3300000, TP_POWER, 1);

	if(i2c_add_driver(&tpd_i2c_driver)!=0) {
		printk("%s() unable to add i2c driver.\n", __func__);
		return -1;
	}

	if (tpd_load_status == 0) {
		printk("add error touch panel driver.\n");
		i2c_del_driver(&tpd_i2c_driver);
		return -1;
	}

	match_gsl_tp_button(); //gslx_config.c

	tpd_type_cap = 1;

	printk("==tpd_local_init end==\n");
	return 0;
}

/* Function to manage low power suspend */
static void tpd_suspend(struct device *h)
{
	printk("[TouchScreen] %s() start. \n", __func__);
	if(gsl_proc_flag == 1){
		return;
	}

	tpd_halt = 1;
	disable_irq(TOUCH_IRQ);

	tpd_gpio_output(GTP_RST_PORT, 0);

}

/* Function to manage power-on resume */
void tpd_resume(struct device *h)
{
	printk("[TouchScreen] %s() start. \n", __func__);
    if(gsl_proc_flag == 1){
        return;
    }

	printk("In %s , gsl_seperate_type = %d \n", __func__, gsl_seperate_type);
	tpd_gpio_output(GTP_RST_PORT, 1);
	msleep(30);
	{
		reset_chip(i2c_client);
		startup_chip(i2c_client);
		check_mem_data(i2c_client);
	}

	//mt_eint_unmask(CUST_EINT_TOUCH_PANEL_NUM);
	enable_irq(TOUCH_IRQ);
	tpd_halt = 0;
}

static struct tpd_driver_t tpd_device_driver = {
	.tpd_device_name = GSLX680_NAME,
	.tpd_local_init = tpd_local_init,
	.suspend = tpd_suspend,
	.resume = tpd_resume,
	.tpd_have_button = 0,
};

/* called when loaded into kernel */
static int __init tpd_driver_init(void) {

	if(KERNEL_POWER_OFF_CHARGING_BOOT == get_boot_mode())
		return 0;

	tpd_get_dts_info();

	printk("[TouchScreen] Start \n\t Sileadinc gslX680 touch panel driver init \n");

	if(tpd_driver_add(&tpd_device_driver) < 0)
		printk("add gslX680 driver failed\n");

//================ sysfs interface init ========================

	return 0;
}

/* should never be called */
static void __exit tpd_driver_exit(void) {
	printk("Sileadinc gslX680 touch panel driver exit\n");
	//input_unregister_device(tpd->dev);
	tpd_driver_remove(&tpd_device_driver);
}

module_init(tpd_driver_init);
module_exit(tpd_driver_exit);
