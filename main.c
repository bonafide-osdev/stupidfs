#include "diag.h"
#include "os.h"
#include "types.h"
#include "vfs.h"

static thread_num vfs;

void entry(void){
	u32 code;
	thread_num sender;
	detectfs_request request;
	
	set_ipc_name("stupidfs");
	
	vfs = get_vfs();
	
	char name[16] = "stupidfs";
	send_ipc(vfs, 0xfe, name, sizeof(name), NULL, 0);  //let vfs know we exist
	
	while(1){
		receive_ipc(&sender, &code, &request, sizeof(detectfs_request), NULL, 0);
		if(code == 0xff){
			//here we'd check if the disk is using stupidfs
			send_ipc(sender, 1, NULL, 0, NULL, 0); //yup, looks like stupid fs to me
		}else{
			printf("StupidFS: unknown IPC code 0x%x\n", (int)code);
		}
	}
}
