# embinotec esphome kids screen

This project is an eink project to display calender and school lessons on an eInk paper display


## Install

** Install Stundenplan json **
- Change the stundenplan-<kidsname>.json according to your needs.
- Copy the json to your HomeAssistant copy under `www/local/stundenplan`.
- Install Stundenplan-cart from HA Marketplace.

** Install templates in HomeAssistant **
- Add folder `templates` in homeAssistant/config 
    ``` bash 
    mkdir templates
    ```
- Add the following line to your `configuration.yaml` to include all valid templates
  ``` yaml
  template: !include_dir_merge_list templates/
  ```
- Copy the {project}\HomeAssistant\template_*.yaml into templates folder
- Do a full restart your HomeAssistant instance.

- ATTENTION: Make sure that esphome device is connected in HomeAssistant.
  ```
    Einstellungen -> Geräte -> ESPHome
  ```
  Use the followin encryption key `J0DOI2lEiIdBEfqZsHyJGJo89SXCUBeVVLK/Yt2Id8s=`