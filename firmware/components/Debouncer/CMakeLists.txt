idf_component_register(SRCS "Debouncer.cpp"
                    INCLUDE_DIRS "include"
                    REQUIRES Button
                    PRIV_REQUIRES esp_timer)
