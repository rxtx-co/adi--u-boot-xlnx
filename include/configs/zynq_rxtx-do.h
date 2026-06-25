/*
 * (C) Copyright 2012 Michal Simek <monstr@monstr.eu>
 * (C) Copyright 2013 Xilinx, Inc.
 *
 * Common configuration options for all Zynq boards.
 *
 * SPDX-License-Identifier:	GPL-2.0+
 */


#ifndef __CONFIG_ZYNQ_RXTX_DO_H
#define __CONFIG_ZYNQ_RXTX_DO_H

#define CONFIG_DFU_SF

# define DFU_ALT_INFO_SF \
"dfu_sf_info="\
"set dfu_alt_info " \
"${boot_image} raw 0x0 0xE0000\\\\;" \
"${kernel_image} raw 0x100000 0x500000\\\\;" \
"${devicetree_image} raw 0x600000 0x20000\\\\;" \
"${ramdisk_image} raw 0x620000 0xCE0000\\\\;" \
"${bitstream_image} raw 0x1300000 0xD00000\0" \
"dfu_sf=run dfu_sf_info && dfu 0 sf 0:0:40000000:0\0"

# define DFU_ALT_INFO_SF1 \
"dfu_sf_info="\
"set dfu_alt_info " \
"boot.dfu raw 0x0 0x100000\\\\;" \
"firmware.dfu raw 0x200000 0x1E00000\\\\;" \
"uboot-extra-env.dfu raw 0xFF000 0x1000\\\\;" \
"uboot-env.dfu raw 0x100000 0x20000\\\\;" \
"spare.dfu raw 0x120000 0xE0000\0" \
"dfu_sf=gpio set 15;set stdout serial@e0000000;echo Entering DFU SF mode ... && run dfu_sf_info && dfu 0 sf 0:0:40000000:0 && if test -n ${dfu_alt_num} && test ${dfu_alt_num} = 1; "\
"then set fit_size ${filesize} && set dfu_alt_num && env save; fi;gpio clear 15;\0"



#define CONFIG_EXTRA_ENV_SETTINGS	\
	"ethaddr=00:0a:35:00:01:22\0"	\
	"ipaddr=192.168.2.1\0"	\
	"ipaddr_host=192.168.2.10\0"	\
	"netmask=255.255.255.0\0"	\
	"kernel_image=uImage\0"	\
	"fit_load_address=0x2080000\0" \
	"fit_config=config@0\0" \
	"extraenv_load_address=0x207E000\0" \
	"ramdisk_image=uramdisk.image.gz\0"	\
	"ramdisk_load_address=0x4000000\0"	\
	"devicetree_image=devicetree.dtb\0"	\
	"devicetree_load_address=0x2000000\0"	\
	"bitstream_image=system.bit.bin\0"	\
	"boot_image=BOOT.bin\0"	\
	"loadbit_addr=0x100000\0"	\
	"loadbootenv_addr=0x2000000\0" \
	"fit_size=0x900000\0"	\
	"devicetree_size=0x20000\0"	\
	"ramdisk_size=0x400000\0"	\
	"bitstream_size=0x400000\0" \
	"boot_size=0xF00000\0"	\
	"fdt_high=0x20000000\0"	\
	"initrd_high=0x20000000\0"	\
	"bootenv=uEnv.txt\0" \
	"maxcpus=1\0" \
	"clear_reset_cause=mw f8000008 df0d && mw f8000258 00400000 && mw f8000004 767b\0" \
	"loadbootenv=load mmc 0 ${loadbootenv_addr} ${bootenv}\0" \
	"importbootenv=echo Importing environment from SD ...; " \
		"env import -t ${loadbootenv_addr} $filesize\0" \
	"sd_uEnvtxt_existence_test=test -e mmc 0 /uEnv.txt\0" \
	"preboot=if test $modeboot = sdboot && env run sd_uEnvtxt_existence_test; " \
			"then if env run loadbootenv; " \
				"then env run importbootenv; " \
			"fi; " \
		"fi; \0" \
	"refclk_source=internal\0" \
	"mode=1r1t\0" \
	"qspiboot_extraenv=sf read ${extraenv_load_address} 0xFF000 0x1000 && " \
		"env import -c ${extraenv_load_address} 0x1000 || true \0" \
	"read_sf=sf probe 0:0 50000000 0 && run qspiboot_extraenv &&" \
		"sf read ${fit_load_address} 0x200000 ${fit_size} && " \
		"iminfo ${fit_load_address} || " \
		"sf read ${fit_load_address} 0x200000  0x1E00000; \0" \
	"ramboot_verbose=adi_hwref;echo Copying Linux from DFU to RAM... && " \
		"run dfu_ram;" \
		"envversion;setenv bootargs console=ttyPS0,115200 maxcpus=${maxcpus} rootfstype=ramfs root=/dev/ram0 rw earlyprintk clk_ignore_unused uboot=\"${uboot-version}\" && " \
		"bootm ${fit_load_address}#${fit_config}\0" \
	"qspiboot_verbose=adi_hwref;echo Copying Linux from QSPI flash to RAM... && " \
		"run read_sf && " \
		"envversion;setenv bootargs console=ttyPS0,115200 maxcpus=${maxcpus} rootfstype=ramfs root=/dev/ram0 rw earlyprintk clk_ignore_unused uboot=\"${uboot-version}\" && " \
		"bootm ${fit_load_address}#${fit_config} || echo BOOT failed entering DFU mode ... && run dfu_sf \0" \
	"qspiboot=set stdout nulldev;adi_hwref;test -n $PlutoRevA || gpio input 14 && set stdout serial@e0000000 && sf probe && sf protect lock 0 100000 && run dfu_sf;  " \
		"set stdout serial@e0000000;" \
		"itest *f8000258 == 480003 && run clear_reset_cause && run dfu_sf; " \
		"itest *f8000258 == 480007 && run clear_reset_cause && run ramboot_verbose; " \
		"itest *f8000258 == 480006 && run clear_reset_cause && run qspiboot_verbose; " \
		"itest *f8000258 == 480002 && run clear_reset_cause && exit; " \
		"echo Booting silently && set stdout nulldev; " \
		"run read_sf ; " \
		"envversion;setenv bootargs console=ttyPS0,115200 maxcpus=${maxcpus} rootfstype=ramfs root=/dev/ram0 rw quiet loglevel=4 clk_ignore_unused uboot=\"${uboot-version}\" && " \
		"bootm ${fit_load_address}#${fit_config} || set stdout serial@e0000000;echo BOOT failed entering DFU mode ... && sf protect lock 0 100000 && run dfu_sf \0" \
	"jtagboot=env default -a;sf probe && sf protect unlock 0 100000 && run dfu_sf; \0" \
	"uenvboot=" \
		"if run loadbootenv; then " \
			"echo Loaded environment from ${bootenv}; " \
			"run importbootenv; " \
		"fi; " \
		"if test -n $uenvcmd; then " \
			"echo Running uenvcmd ...; " \
			"run uenvcmd; " \
		"fi\0" \
        "sdboot=if mmcinfo; then " \
                        "run uenvboot; " \
                        "echo Copying Linux from SD to RAM... && " \
                        "load mmc 0 ${fit_load_address} ${kernel_image} && " \
                        "load mmc 0 ${devicetree_load_address} ${devicetree_image} && " \
                        "load mmc 0 ${ramdisk_load_address} ${ramdisk_image} && " \
                        "bootm ${fit_load_address} ${ramdisk_load_address} ${devicetree_load_address}; " \
                "fi\0" \
	"usbboot=if usb start; then " \
			"run uenvboot; " \
			"echo Copying Linux from USB to RAM... && " \
			"load usb 0 ${fit_load_address} ${kernel_image} && " \
			"load usb 0 ${devicetree_load_address} ${devicetree_image} && " \
			"load usb 0 ${ramdisk_load_address} ${ramdisk_image} && " \
			"bootm ${fit_load_address} ${ramdisk_load_address} ${devicetree_load_address}; " \
		"fi\0" \
	DFU_ALT_INFO \
	DFU_ALT_INFO_SF1


#undef DFU_ALT_INFO
#undef DFU_ALT_INFO_SF1



#include <configs/zynq-common.h>

#endif /* __CONFIG_ZYNQ_RXTX_DO_H */



