idf_component_register(
    SRCS "UART-PN532Killer.c" "Ntag/Ntag.c"
    INCLUDE_DIRS "." "Ntag"
    REQUIRES driver freertos
)
