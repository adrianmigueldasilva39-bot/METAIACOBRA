TARGET		:= 8ball-ps3
SOURCES		:= source
DATA		:= data
INCLUDES	:=
TITLE		:= 8 Ball Pool PS3
APPID		:= HBPOOL001
CONTENTID	:= UP0001-$(APPID)_00-0000000000000000
CFLAGS		:= -O3 -Wall -mcpu=cell -ffast-math -funroll-loops
CXXFLAGS	:= $(CFLAGS)
LDFLAGS		:=
LIBS		:= -ltiny3d -lrsx -lgcm_sys -lio -lsysutil -lsysfs -lrt -llv2 -lm
include $(PSL1GHT)/ppu_rules