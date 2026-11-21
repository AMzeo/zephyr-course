#ifndef OUR_DRIVER_H
#define OUR_DRIVER_H

#include <zephyr/device.h>

struct our_custom_api {
    int (*increment_count)(const struct device *dev);
    int (*set_count)(const struct device *dev, int value);
};

static inline int our_custom_increment_count(const struct device *dev)
{
    const struct our_custom_api *api =
        (const struct our_custom_api *)dev->api;

    return api->increment_count(dev);
}

static inline int our_custom_set_count(const struct device *dev, int value)
{
    const struct our_custom_api *api =
        (const struct our_custom_api *)dev->api;

    return api->set_count(dev, value);
}

#endif