/* SPDX-License-Identifier: (GPL-2.0+ OR MIT) */
/*
 * Out-of-tree compatibility for the Rockchip MPP drivers.
 *
 * The in-tree Rockchip BSP kernel exports a set of private helpers from the
 * Rockchip IOMMU and PM-domain drivers.  Mainline kernels do not export them
 * (and, for rockchip_iommu.h, do not even provide the header).
 *
 * When the running kernel provides the helpers, use them.  Otherwise fall
 * back to the generic kernel mechanisms the MPP driver already relies on:
 *
 *  - runtime PM keeps the consumer's power domain and its IOMMU active
 *    through the device link set up by of_iommu_configure();
 *  - the IOMMU is enabled/disabled by the in-tree driver on attach/detach;
 *  - QoS/idle-request tuning is a performance hint only.
 *
 * The fallbacks therefore never touch hardware directly and cannot conflict
 * with the in-tree Rockchip IOMMU/PM-domain drivers.
 */

#ifndef __MPP_KERNEL_COMPAT_H__
#define __MPP_KERNEL_COMPAT_H__

#include <linux/device.h>
#include <linux/errno.h>
#include <linux/types.h>

#ifdef MPP_HAVE_ROCKCHIP_IOMMU
#include <soc/rockchip/rockchip_iommu.h>
#else
/*
 * Mainline rockchip-iommu has no such exports.  The consumer device link
 * created for the "iommus" phandle keeps the IOMMU runtime-resumed while the
 * MPP device is active, and the in-tree driver programs the MMU in
 * ->attach_dev().
 */
static inline int rockchip_iommu_enable(struct device *dev)
{
	return 0;
}

static inline int rockchip_iommu_disable(struct device *dev)
{
	return 0;
}

static inline bool rockchip_iommu_is_enabled(struct device *dev)
{
	return true;
}

static inline void rockchip_iommu_mask_irq(struct device *dev)
{
}

static inline void rockchip_iommu_unmask_irq(struct device *dev)
{
}

/*
 * A forced MMU reset is only used by the rkvdec2 recovery paths, which fall
 * back to a full codec reset when this fails.
 */
static inline int rockchip_iommu_force_reset(struct device *dev)
{
	return -ENODEV;
}
#endif /* MPP_HAVE_ROCKCHIP_IOMMU */

#ifdef MPP_HAVE_ROCKCHIP_PM_DOMAIN
#include <soc/rockchip/pm_domains.h>
#else
/*
 * Mainline genpd powers the RKVDEC/RKVENC domains through the consumer's
 * runtime PM, so direct on/off is neither needed nor safe to duplicate.
 * PD_IS_ON reports "on" to keep the SoC-specific GRF switch paths from
 * issuing the (no-op) on/off pair.
 */
static inline int rockchip_pmu_pd_on(struct device *dev)
{
	return 0;
}

static inline int rockchip_pmu_pd_off(struct device *dev)
{
	return 0;
}

static inline bool rockchip_pmu_pd_is_on(struct device *dev)
{
	return true;
}

static inline int rockchip_pmu_idle_request(struct device *dev, bool idle)
{
	return 0;
}

static inline int rockchip_save_qos(struct device *dev)
{
	return 0;
}

static inline int rockchip_restore_qos(struct device *dev)
{
	return 0;
}
#endif /* MPP_HAVE_ROCKCHIP_PM_DOMAIN */

#endif /* __MPP_KERNEL_COMPAT_H__ */
