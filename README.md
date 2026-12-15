# embinotec esphome kids screen

![CI](https://github.com/embinotec/embinotec-esphome-kids-screen/actions/workflows/ci.yml/badge.svg)](https://github.com/embinotec/embinotec-esphome-kids-screen/actions/workflows/ci.yml)
[![Made for ESPHome](https://img.shields.io/badge/Made%20for-ESPHome-blue?logo=esphome)](https://esphome.io/guides/made_for_esphome/)
[![ESPHome Version](https://img.shields.io/badge/ESPHome-%E2%89%A52026.8.0-green)](https://esphome.io/changelog/)
[![License](https://img.shields.io/github/license/embinotec/embinotec-esphome-kids-screen)](LICENSE)
[![GitHub Pages](https://img.shields.io/website?url=https%3A%2F%2Fembinotec.github.io%2Fembinotec-esphome-kids-screen%2F&label=GitHub%20Pages&up_message=online&down_message=offline)](https://embinotec.github.io/embinotec-esphome-kids-screen/)

![Made for ESPHome](https://esphome.io/images/made-for-esphome-black-on-white.svg)

This project is an eink project to display calender and school lessons on an eInk paper display

## Install

### Install Stundenplan json 
- Change the stundenplan-<kidsname>.json according to your needs.
- Copy the json to your HomeAssistant copy under `www/local/stundenplan`.
- Install Stundenplan-cart from HA Marketplace.

### Install templates in HomeAssistant 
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