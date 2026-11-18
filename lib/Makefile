BUILD_DIR=../build
RM=rm -f -r

ifndef CC_FLAGS
$(error Запускайте make из корня проекта)
endif

src = $(wildcard *.c)
obj = $(src:.c=.o)

all: $(obj)

%.o: %.c
	$(CC) $(CC_FLAGS) -o $(BUILD_DIR)/$@ $^

clean:
	${RM} *.o
