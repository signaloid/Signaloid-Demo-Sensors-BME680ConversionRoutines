SOURCES	=\
	BME680-patched-driver/bme680.c\
	main.c\
	kernel.c\
	bme680-conversion-routines-uxhw.c\
	bme680-conversion-routines-monte-carlo.c\
	utilities.c\
	common.c\

CFLAGS += -IBME680-patched-driver/
