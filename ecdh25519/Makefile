# ECDH25519 Project Makefile
# Modify the source lists below to add your own C and assembly files

# Add your C source files here:
PROJECT_C_SOURCES = test.c fe25519.c group.c smult.c group_base_table16.c
# Add your assembly source files here:
PROJECT_ASM_SOURCES = fe25519_asm.S select_asm.S point_asm.S

# Convert sources to object file paths
PROJECT_C_OBJS = $(addprefix obj/,$(PROJECT_C_SOURCES:.c=.c.o))
PROJECT_ASM_OBJS = $(addprefix obj/,$(PROJECT_ASM_SOURCES:.S=.S.o))
PROJECT_OBJS = $(PROJECT_C_OBJS) $(PROJECT_ASM_OBJS)

# Test switches: make PLATFORM=qemu TEST="FIELD_TEST GOLDEN"
# (HAVE_MUL512 additionally tests an asm fe25519_mul512). Empty = normal build.
CFLAGS += $(addprefix -D,$(TEST))

# Include the common build infrastructure
include ../common/common.mk