int _system_pre_init(void)
{
    return 0;
}

extern int main(void);

int _args_main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    return main();
}

__attribute__((weak)) void exit(int status)
{
    (void)status;
    while (1) { }
}
