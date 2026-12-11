# Collects all .c files under src/ and any subdirectories created later.
# Re-run `idf.py reconfigure` (or `idf.py build`) after adding new source files.
file(GLOB_RECURSE custom_sources "*.c")

idf_component_register(
    SRCS
        ${custom_sources}

    INCLUDE_DIRS
        "../inc"
        # Add header subdirectories under inc/ here as needed (e.g., "../inc/<subdir>")

    REQUIRES
        esp_driver_gpio esp_driver_i2s
)
