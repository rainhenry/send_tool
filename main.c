
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <pcap/pcap.h>

#define PCAP_ERRBUF_SIZE   256

char errbuf[PCAP_ERRBUF_SIZE];


unsigned char send_buf[] = 
{
    0x08, 0x26, 0xae, 0x3b, 0xbb, 0x25, 0xd8, 0x5e, 0xd3, 0x35, 0x01, 0x02, 0x08, 0x06, 0x00, 0x01,
    0x08, 0x00, 0x06, 0x04, 0x00, 0x02, 0xd8, 0x5e, 0xd3, 0x35, 0x01, 0x02, 0xc0, 0xa8, 0x64, 0x7a,
    0x08, 0x26, 0xae, 0x3b, 0xbb, 0x25, 0xc0, 0xa8, 0x64, 0x32
};

int main(int argc, char** argv)
{

    printf("========send_tool  begin=============\n");

    //  参数检查
    if(argc != 2)
    {
        printf("[Error] input argc num error!\n");
    }

    //  打开网口
    pcap_t *pcap_handle = NULL;
    memset(errbuf, 0, PCAP_ERRBUF_SIZE);
    pcap_handle = pcap_create(argv[1], errbuf);
	  if(!pcap_handle)
    {
		    printf("[Error] pcap_create %s error, %s\n", argv[1], errbuf);
	  }

    //  参数设置
    pcap_set_snaplen(pcap_handle, 65536);
    pcap_set_promisc(pcap_handle, 0);
    pcap_set_timeout(pcap_handle, 1);
    pcap_set_immediate_mode(pcap_handle, 1);
    pcap_set_tstamp_type(pcap_handle, PCAP_TSTAMP_ADAPTER);
    pcap_set_tstamp_type(pcap_handle, PCAP_TSTAMP_HOST_HIPREC);
    pcap_set_tstamp_type(pcap_handle, PCAP_TSTAMP_HOST_LOWPREC);
    pcap_set_tstamp_type(pcap_handle, PCAP_TSTAMP_HOST);
    pcap_set_tstamp_precision(pcap_handle, PCAP_TSTAMP_PRECISION_MICRO);
    pcap_activate(pcap_handle);

    //  发送
    printf("[Info] Send len = %ld\n", sizeof(send_buf));
    pcap_sendpacket(pcap_handle, send_buf, sizeof(send_buf));

    //  关闭
    pcap_close(pcap_handle);

    printf("========send_tool  end  =============\n");
    return 0;
}

