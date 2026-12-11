/**
 * Copyright (c) 2021 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include "pico/stdlib.h"
// For ADC input:
#include "hardware/adc.h"
#include "hardware/dma.h"
// For resistor DAC output:
#include "pico/multicore.h"
#include "hardware/irq.h"

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/dma.h"
#include "hardware/irq.h"

#define CAPTURE_DEPTH 512
#define GPIO_MASK 0xFF

// Two DMA capture buffers
uint16_t capture_buf[2][CAPTURE_DEPTH]
    __attribute__((aligned(CAPTURE_DEPTH * sizeof(uint16_t))));

uint dma_chan_a;
uint dma_chan_b;

volatile uint32_t buffer_ready = 0;


// DMA interrupt handler
void dma_handler() {

    uint32_t status = dma_hw->ints0;

    // Clear interrupt flags
    dma_hw->ints0 = status;

    if (status & (1u << dma_chan_a)) {
        buffer_ready |= 1u;
    }

    if (status & (1u << dma_chan_b)) {
        buffer_ready |= 2u;
    }
}

uint8_t to_quinary(uint16_t value) {
    if (value >= 4096)
        return 4;

    return (value * 5) / 4096;
}

float averages[2];

int main() {

    stdio_init_all();

    // Configure GPIO0-GPIO7 as outputs
    for (int i = 0; i < 8; i++) {
        gpio_init(i);
        gpio_set_dir(i, GPIO_OUT);
    }

    // Initialize ADC
    adc_init();
    adc_gpio_init(26);
    adc_gpio_init(27);
    
    adc_set_round_robin(0x03);

    adc_select_input(0);

    // Enable ADC FIFO
    adc_fifo_setup(
        true,   // Write each completed conversion to FIFO
        true,   // Enable DMA data request
        1,      // DREQ when at least 1 sample present
        false,  // No error bit
        false    // 8-bit samples
    );

    // ADC sampling rate
    adc_set_clkdiv(8192);

    // Claim two DMA channels
    dma_chan_a = dma_claim_unused_channel(true);
    dma_chan_b = dma_claim_unused_channel(true);


    // DMA channel A configuration
    dma_channel_config cfg_a =
        dma_channel_get_default_config(dma_chan_a);

    channel_config_set_transfer_data_size(&cfg_a, DMA_SIZE_16);
    channel_config_set_read_increment(&cfg_a, false);
    channel_config_set_write_increment(&cfg_a, true);
    channel_config_set_dreq(&cfg_a, DREQ_ADC);
    channel_config_set_chain_to(&cfg_a, dma_chan_b);
    channel_config_set_ring(&cfg_a, true, 10);


    // DMA channel B configuration
    dma_channel_config cfg_b =
        dma_channel_get_default_config(dma_chan_b);

    channel_config_set_transfer_data_size(&cfg_b, DMA_SIZE_16);
    channel_config_set_read_increment(&cfg_b, false);
    channel_config_set_write_increment(&cfg_b, true);
    channel_config_set_dreq(&cfg_b, DREQ_ADC);
    channel_config_set_chain_to(&cfg_b, dma_chan_a);
    channel_config_set_ring(&cfg_b, true, 10);


    // Configure DMA channel A
    dma_channel_configure(
        dma_chan_a,
        &cfg_a,
        capture_buf[0],
        &adc_hw->fifo,
        CAPTURE_DEPTH,
        false
    );


    // Configure DMA channel B
    dma_channel_configure(
        dma_chan_b,
        &cfg_b,
        capture_buf[1],
        &adc_hw->fifo,
        CAPTURE_DEPTH,
        false
    );


    // Enable DMA interrupts
    dma_channel_set_irq0_enabled(dma_chan_a, true);
    dma_channel_set_irq0_enabled(dma_chan_b, true);

    irq_set_exclusive_handler(DMA_IRQ_0, dma_handler);
    irq_set_enabled(DMA_IRQ_0, true);


   // printf("Continuous ADC capture started\n");


    // Start ADC and DMA
    adc_run(true);

    dma_start_channel_mask(1u << dma_chan_a);
    uint32_t triggernum;

    // Continuous capture and printing
    while (true) {

        // Read ready flags atomically
        uint32_t irq_state = save_and_disable_interrupts();

        uint32_t ready = buffer_ready;
        buffer_ready = 0;

        restore_interrupts(irq_state);

        int capturebufnum;
        // Process buffer A
        if (ready & 1u) {
            capturebufnum = 0;
        } else if (ready & 2u) {
            capturebufnum = 1;
        } else {
            continue;
        }

        for (int i = 0; i < CAPTURE_DEPTH; i+=2) {
            uint16_t adc0 = capture_buf[capturebufnum][i] & 0x0FFF;
            uint16_t adc1 = capture_buf[capturebufnum][i + 1] & 0x0FFF;
            averages[0] += adc0;
            averages[1] += adc1;                                  
        }
        averages[0]/=(CAPTURE_DEPTH/2);
        averages[1]/=(CAPTURE_DEPTH/2);
        triggernum = to_quinary(averages[0]) + to_quinary(averages[1])*5;
        printf("%f,%f,%d\n", averages[0], averages[1], triggernum);
        gpio_put_masked(GPIO_MASK, triggernum);


        // Process buffer B
        

        //     for (int i = 0; i < CAPTURE_DEPTH; i+=2) {
        //         uint16_t adc0 = capture_buf[1][i] & 0x0FFF;
        //         uint16_t adc1 = capture_buf[1][i + 1] & 0x0FFF;
        //         printf("%u-%u\n", adc0, adc1);
        //     }
        // }
    }

    return 0;
}
