if (CONFIG_OUR_DRIVER)
        target_sources(app PRIVATE our_driver.c our_custom.c)
        if (CONFIG_SHELL)
               target_sources(app PRIVATE our_driver_shell.c)
        endif ()       

endif ()