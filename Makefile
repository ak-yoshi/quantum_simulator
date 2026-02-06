# makefile

# define compiler
MPICXX := mpic++
NVCC   := nvcc

# define suffix
SRC_SUFFIX := .cu

# define CUDA archtechture
ARCH := sm_86

# define flags
CFLAGS  := -std=c++20
CUFLAGS := -arch=$(ARCH) --expt-relaxed-constexpr --relocatable-device-code=true -Xcompiler -fPIC
LNFLAGS := -dlink -arch=$(ARCH) -lcudart -lcudadevrt
LDFLAGS := -L$(subst :, -L, $(LD_LIBRARY_PATH)) -lcudart -lcudadevrt -lcustatevec -lcurand -lgtest -lcuda

# define source, object and dependency directory path
SRC_PATH := $(shell find ./src -type d)
OBJ_PATH := bin/obj
BIN_PATH := bin

# define include path
INCLUDE := -I$(subst :, -I, $(CPATH)) $(foreach dir, $(SRC_PATH), -I$(dir))

# define path for source, object and dependency file
SRCS := $(foreach suffix, $(SRC_SUFFIX), $(filter %$(suffix), $(foreach dir, $(SRC_PATH), $(wildcard $(dir)/*))))
OBJS := $(addprefix $(OBJ_PATH)/, $(foreach suffix, $(SRC_SUFFIX), $(filter %.o, $(patsubst %$(suffix), %$(suffix).o, $(SRCS)))))
DEPS := $(addprefix $(OBJ_PATH)/, $(foreach suffix, $(SRC_SUFFIX), $(filter %.d, $(patsubst %$(suffix), %$(suffix).d, $(SRCS)))))
LNKS := $(addprefix $(OBJ_PATH)/, link.l)

# define build flag
ifeq ($(build), debug)
	CFLAGS  += -O0 -g -DDEBUG_MODE
	CUFLAGS += -G
	TARGET := $(BIN_PATH)/out.debug
else ifeq ($(build), release)
	CFLAGS  += -O2 -DRELEASE_MODE
	TARGET := $(BIN_PATH)/out.release
else ifeq ($(build), opt)
	CFLAGS  += -O3 -DOPT_MODE
	TARGET := $(BIN_PATH)/out.release
else
	CFLAGS  += -O2 -DRELEASE_MODE
	TARGET := $(BIN_PATH)/out.release
endif

# task
.PHONY: all clean
all: $(TARGET)

# link
$(TARGET):$(LNKS) $(OBJS)
	@if [ ! -e `dirname $@` ]; then mkdir -p `dirname $@`; fi
	$(MPICXX) -o $@ $^ $(LDFLAGS)

# compile .cu.o -> link.l
$(LNKS):$(OBJS)
	@if [ ! -e `dirname $@` ]; then mkdir -p `dirname $@`; fi
	$(NVCC) -o $@ $^ $(LNFLAGS)

# compile .cu -> .cu.o
$(OBJ_PATH)/%.cu.o:%.cu
	@if [ ! -e `dirname $@` ]; then mkdir -p `dirname $@`; fi
	$(NVCC) -o $@ -c $< $(CFLAGS) $(CUFLAGS) $(INCLUDE)

# make dependency .cu -> .cu.d
$(OBJ_PATH)/%.cu.d:%.cu
	@if [ ! -e `dirname $@` ]; then mkdir -p `dirname $@`; fi
	@$(NVCC) -MM -MP $(INCLUDE) $< | sed -e '1s:\(.*\)\.o:$(@:%.d=%.o):' -e 's, /[^ ]*,,g' -e '/  \\/d' > $@

# echo
info:
	@echo "[Infomation]"
	@echo "TARGET = " $(TARGET)
	@echo "SRC_PATH = " $(SRC_PATH)
	@echo "SRCS = " $(SRCS)
	@echo "OBJS = " $(OBJS)
	@echo "DEPS = " $(DEPS)
	@echo "LNKS = " $(LNKS)

# clean
clean:
	rm -rf $(BIN_PATH)/* $(OBJ_PATH)/*