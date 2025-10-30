#include "driver_flash.h"

nvs_handle_t flash_handle;
esp_err_t err;
float test=1.5;
flash_data_union flash_union_buffer[EEPROM_PAGE_LENGTH];                    // FLASH 操作的数据缓冲区

void flash_init(void)
{
    err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        // NVS partition was truncated and needs to be erased
        // Retry nvs_flash_init
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK( err );
}

void write_flash(void)
{
    //open
    printf("\n");
    printf("Opening Non-Volatile Storage (NVS) handle... ");
    err = nvs_open("storage", NVS_READWRITE, &flash_handle);
    if (err != ESP_OK) {
        printf("Error (%s) opening NVS handle!\n", esp_err_to_name(err));
    } else {
        printf("Done\n");
    }
    //write
    err = nvs_set_blob(flash_handle, "f_arr", flash_union_buffer, sizeof(flash_union_buffer));
    if (err == ESP_OK) 
    {
        nvs_commit(flash_handle);             // 真正写进 flash
        printf("write OK");
    } else
    {
        printf("write err %s", esp_err_to_name(err));

    }
    // Close
    nvs_close(flash_handle);
}

void read_flash(void)
{
    //open
    printf("\n");
    printf("Opening Non-Volatile Storage (NVS) handle... ");
    err = nvs_open("storage", NVS_READWRITE, &flash_handle);
    if (err != ESP_OK) {
        printf("Error (%s) opening NVS handle!\n", esp_err_to_name(err));
    } else {
        printf("Done\n");
    }
    //write
    size_t len = sizeof(flash_union_buffer);
    err = nvs_get_blob(flash_handle, "f_arr", flash_union_buffer, &len);
    // Close
    nvs_close(flash_handle);
}
void flash_buffer_clear (void)
{
    memset(flash_union_buffer, 0xFF, EEPROM_PAGE_LENGTH);
}

void flash_buffer_write(void)
{
    flash_buffer_clear();

    flash_union_buffer[0].float_type = test;

    write_flash();
}

void flash_buffer_read(void)
{
    flash_buffer_clear();

    read_flash();
    test = flash_union_buffer[0].float_type;
}