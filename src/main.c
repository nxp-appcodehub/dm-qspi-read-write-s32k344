/*==================================================================================================
* Project : RTD AUTOSAR 4.9
* Platform : CORTEXM
* Peripheral : S32K3XX
* Dependencies : none
*
* Autosar Version : 4.9.0
* Autosar Revision : ASR_REL_4_9_REV_0000
* Autosar Conf.Variant :
* SW Version : 7.0.0
* Build Version : S32K3_RTD_7_0_0_QLP03_D2512_ASR_REL_4_9_REV_0000_20251210
*
* Copyright 2020 - 2026 NXP
*
*   NXP Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
==================================================================================================*/

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
 ==================================================================================================*/
#include "Mcal.h"
#include "Clock_Ip.h"
#include "Siul2_Dio_Ip.h"
#include "OsIf.h"
#include "Siul2_Port_Ip.h"
#include "w25q_flash.h"

/*==================================================================================================
 *                                      GLOBAL VARIABLES
 ==================================================================================================*/
volatile int exit_code = 0;

/*==================================================================================================
 *                                   LOCAL FUNCTION PROTOTYPES
 ==================================================================================================*/
static void LED_SetRed(void);
static void LED_SetGreen(void);
static void LED_SetBlue(void);
static void LED_SetYellow(void);
static void LED_AllOff(void);
static void Delay_ms(volatile uint32 ms);

/*==================================================================================================
 *                                           MAIN FUNCTION
 ==================================================================================================*/
int main(void) {
    Qspi_Ip_StatusType st;
    uint32 sectorIdx, sectorAddr;
    uint32 testBaseSector = 0U;
    uint32 pagesPerSector = 0U;
    uint32 p, pageAddr;
    boolean sectorPass;
    uint8 idCheckBuf[3] = { 0U, 0U, 0U };
    uint8 *txBuf = NULL_PTR;
    uint8 *rxBuf = NULL_PTR;

    /*==============================================================================================
     *                                 SYSTEM INITIALIZATION
     ==============================================================================================*/

    /* ═══ 1. CLOCK ═══ */
    Clock_Ip_Init(&Clock_Ip_aClockConfig[0U]);
    OsIf_Init(NULL_PTR);

    /* ═══ 2. PINS ═══ */
    Siul2_Port_Ip_Init(
        NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals,
        g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals);
    LED_AllOff();
    Delay_ms(100U);

	/* ═══ 3. QSPI CONTROLLER ═══ */
	st = W25Q_ControllerInit();
	if (STATUS_QSPI_IP_SUCCESS != st) {
		exit_code = 1;
	}

	/* ═══ 4. QSPI MEMORY INIT ═══ */
	if (exit_code == 0) {
		st = W25Q_MemoryInit();
		if (STATUS_QSPI_IP_SUCCESS != st) {
			exit_code = 2;
		}
	}

    /* ═══ 4a. Quick communication check via RTD ReadId ═══ */
    if (exit_code == 0) {
        st = W25Q_ReadId(idCheckBuf);
        if ((STATUS_QSPI_IP_SUCCESS == st) && (idCheckBuf[0] != 0x00U)) {
            LED_SetBlue();
            Delay_ms(1500U);
        }
    }

    /* ═══ 5. PHASE 1 — DEVICE INFO (YELLOW) ═══ */
    if (exit_code == 0) {
        LED_SetYellow();
        W25Q_CollectDeviceInfo();
        Delay_ms(1000U);

        if ((boolean)FALSE == g_devInfo.jedecValid) {
            exit_code = 10;
        }
    }

    /* ═══ 5a. Prepare Phase 2 parameters ═══ */
    if (exit_code == 0) {
        testBaseSector = g_devInfo.totalSectors - W25Q_TEST_SECTOR_COUNT;
        pagesPerSector = W25Q_SECTOR_SIZE / W25Q_PAGE_SIZE;

        txBuf = W25Q_GetTxBuffer();
        rxBuf = W25Q_GetRxBuffer();

        LED_SetGreen();
        Delay_ms(1000U);
    }

    /*==============================================================================================
     *                                 MAIN CONTROL LOOP
     ==============================================================================================*/
    while (exit_code == 0) {
        for (sectorIdx = 0U; sectorIdx < W25Q_TEST_SECTOR_COUNT; sectorIdx++) {
            sectorAddr = (testBaseSector + sectorIdx) * W25Q_SECTOR_SIZE;
            sectorPass = TRUE;

            /* ── ERASE (blink red) ── */
            LED_SetRed();
            st = W25Q_EraseSector(sectorAddr);
            if (STATUS_QSPI_IP_SUCCESS != st) {
                g_devInfo.failCount++;
                g_devInfo.lastErrorCode = 3U;
                g_devInfo.lastErrorAddr = sectorAddr;
                sectorPass = FALSE;
            }
            LED_AllOff();
            Delay_ms(30U);

            /* ── ERASE VERIFY (blink blue — it is a read) ── */
            if (sectorPass) {
                LED_SetBlue();
                if ((boolean)FALSE == W25Q_VerifyErased(sectorAddr, W25Q_PAGE_SIZE)) {
                    g_devInfo.failCount++;
                    g_devInfo.lastErrorCode = 7U;
                    g_devInfo.lastErrorAddr = sectorAddr;
                    sectorPass = FALSE;
                }
                LED_AllOff();
                Delay_ms(30U);
            }

            /* ── WRITE pages (blink red per page) ── */
            if (sectorPass) {
                for (p = 0U; p < pagesPerSector; p++) {
                    pageAddr = sectorAddr + (p * W25Q_PAGE_SIZE);
                    W25Q_FillPattern(g_devInfo.passCount + sectorIdx + p,
                                     W25Q_PAGE_SIZE);

                    LED_SetRed();
                    st = W25Q_WritePage(pageAddr, txBuf, W25Q_PAGE_SIZE);
                    LED_AllOff();
                    Delay_ms(30U);

                    if (STATUS_QSPI_IP_SUCCESS != st) {
                        g_devInfo.failCount++;
                        g_devInfo.lastErrorCode = 4U;
                        g_devInfo.lastErrorAddr = pageAddr;
                        sectorPass = FALSE;
                        break;
                    }
                }
            }

            /* ── READ & VERIFY pages (blink blue per page) ── */
            if (sectorPass) {
                for (p = 0U; p < pagesPerSector; p++) {
                    pageAddr = sectorAddr + (p * W25Q_PAGE_SIZE);
                    W25Q_FillPattern(g_devInfo.passCount + sectorIdx + p,
                                     W25Q_PAGE_SIZE);
                    W25Q_ClearRxBuffer(W25Q_PAGE_SIZE, 0xAAU);

                    LED_SetBlue();
                    st = W25Q_Read(pageAddr, rxBuf, W25Q_PAGE_SIZE);
                    LED_AllOff();
                    Delay_ms(30U);

                    if (STATUS_QSPI_IP_SUCCESS != st) {
                        g_devInfo.failCount++;
                        g_devInfo.lastErrorCode = 5U;
                        g_devInfo.lastErrorAddr = pageAddr;
                        sectorPass = FALSE;
                        break;
                    }
                    if ((boolean)FALSE == W25Q_VerifyWritten(W25Q_PAGE_SIZE)) {
                        g_devInfo.failCount++;
                        g_devInfo.lastErrorCode = 6U;
                        g_devInfo.lastErrorAddr = pageAddr;
                        sectorPass = FALSE;
                        break;
                    }
                }
            }

            /* ── RESULT ── */
            if (sectorPass) {
                g_devInfo.passCount++;
                LED_SetGreen();
                Delay_ms(1500U);
                LED_AllOff();
                Delay_ms(300U);
            } else {
                LED_SetRed();
                Delay_ms(500U);
                LED_AllOff();
                Delay_ms(500U);
            }
            g_devInfo.totalCycles++;
        }
    }

    /*==============================================================================================
     *                              FATAL ERROR HANDLER
     ==============================================================================================*/
    while (1) {
        uint32 blink;
        for (blink = 0U; blink < (uint32)exit_code; blink++) {
            LED_SetRed();
            Delay_ms(300000U);
            LED_AllOff();
            Delay_ms(300000U);
        }
        Delay_ms(1500000U);
    }
}

/*==================================================================================================
 *                                       LOCAL FUNCTIONS
 ==================================================================================================*/

/**
 * @brief Set on-board LED to RED (green and blue off)
 */
static void LED_SetRed(void) {
    Siul2_Dio_Ip_WritePin(LED_RED_PORT,   LED_RED_PIN,   1);
    Siul2_Dio_Ip_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, 0);
    Siul2_Dio_Ip_WritePin(LED_BLUE_PORT,  LED_BLUE_PIN,  0);
}

/**
 * @brief Set on-board LED to GREEN (red and blue off)
 */
static void LED_SetGreen(void) {
    Siul2_Dio_Ip_WritePin(LED_RED_PORT,   LED_RED_PIN,   0);
    Siul2_Dio_Ip_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, 1);
    Siul2_Dio_Ip_WritePin(LED_BLUE_PORT,  LED_BLUE_PIN,  0);
}

/**
 * @brief Set on-board LED to BLUE (red and green off)
 */
static void LED_SetBlue(void) {
    Siul2_Dio_Ip_WritePin(LED_RED_PORT,   LED_RED_PIN,   0);
    Siul2_Dio_Ip_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, 0);
    Siul2_Dio_Ip_WritePin(LED_BLUE_PORT,  LED_BLUE_PIN,  1);
}

/**
 * @brief Set on-board LED to YELLOW (red + green on, blue off)
 */
static void LED_SetYellow(void) {
    Siul2_Dio_Ip_WritePin(LED_RED_PORT,   LED_RED_PIN,   1);
    Siul2_Dio_Ip_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, 1);
    Siul2_Dio_Ip_WritePin(LED_BLUE_PORT,  LED_BLUE_PIN,  0);
}

/**
 * @brief Turn off all three on-board LEDs
 */
static void LED_AllOff(void) {
    Siul2_Dio_Ip_WritePin(LED_RED_PORT,   LED_RED_PIN,   0);
    Siul2_Dio_Ip_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, 0);
    Siul2_Dio_Ip_WritePin(LED_BLUE_PORT,  LED_BLUE_PIN,  0);
}

/**
 * @brief Blocking millisecond delay using OsIf system counter
 * @param ms  Number of milliseconds to wait
 */
static void Delay_ms(volatile uint32 ms) {
    uint32 cur     = OsIf_GetCounter(OSIF_COUNTER_SYSTEM);
    uint32 elapsed = 0U;
    uint32 timeout = OsIf_MicrosToTicks(ms * 1000U, OSIF_COUNTER_SYSTEM);

    while (elapsed < timeout) {
        elapsed += OsIf_GetElapsed(&cur, OSIF_COUNTER_SYSTEM);
    }
}

#ifdef __cplusplus
}
#endif
