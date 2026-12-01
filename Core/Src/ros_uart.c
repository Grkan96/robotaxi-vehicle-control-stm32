/*
 * ros_uart.c
 *
 * UART link between ROS (on-board computer) and the vehicle control unit.
 *
 * Command packet, ROS -> STM32 (4 bytes):
 *   [0] control bits  bit0: communication active
 *                     bit1: reverse
 *                     bit2: steering sign (1 = negative)
 *   [1] speed request
 *   [2] steering request (magnitude)
 *   [3] brake request
 *
 * Feedback packet, STM32 -> ROS (6 bytes):
 *   [0] communication active flag
 *   [1] measured speed x 10
 *   [2] steering feedback x 10 (normalized to the +/-29 command range)
 *   [3] brake state
 *   [4] reverse flag
 *   [5] 0xAA sync byte
 */
#include "main.h"
#include "ros_uart.h"
#include <stdbool.h>
#include <math.h>

#define CMD_PACKET_LEN        4U
#define FEEDBACK_PACKET_LEN   6U
#define FEEDBACK_SYNC_BYTE    0xAAU
#define RX_GAP_RESET_MS       5U    /* a pause longer than this starts a new packet */

extern UART_HandleTypeDef huart2;

/* Requests from ROS (defined in main.c) */
extern float request_steering, request_speed;
extern uint8_t request_brake, request_reverse;

/* Vehicle state reported back to ROS (defined in main.c) */
extern float speed_data, real_angle;
extern uint8_t brake_data;

uint8_t ros_com;

static uint8_t rx_buf[CMD_PACKET_LEN];
static uint8_t rx_byte;
static uint8_t rx_idx;
static uint32_t last_rx_tick;
static uint8_t tx_buf[FEEDBACK_PACKET_LEN];

/**
  * @brief Send the feedback packet without blocking (skipped if the previous one is still being sent).
  */
void send_feedback_uart(void)
{
  if (huart2.gState != HAL_UART_STATE_READY)
  {
    return;
  }

  float feedback_steering = 0.0f;
  if (real_angle >= -136.0f && real_angle <= 136.0f)
  {
    feedback_steering = (29.0f * real_angle) / 136.0f;
  }

  tx_buf[0] = ros_com;
  tx_buf[1] = (uint8_t)(fabsf(speed_data * 10.0f));
  tx_buf[2] = (uint8_t)(fabsf(feedback_steering * 10.0f));
  tx_buf[3] = brake_data;
  tx_buf[4] = request_reverse;
  tx_buf[5] = FEEDBACK_SYNC_BYTE;

  HAL_UART_Transmit_IT(&huart2, tx_buf, FEEDBACK_PACKET_LEN);
}

/**
  * @brief Decode a complete command packet.
  */
static void process_command(const uint8_t *pkt)
{
  uint8_t control_bits = pkt[0];

  ros_com         = control_bits & 0x01U;
  request_reverse = (control_bits >> 1) & 0x01U;
  bool steering_negative = ((control_bits >> 2) & 0x01U) != 0U;

  request_speed    = (float)pkt[1];
  request_steering = steering_negative ? -(float)pkt[2] : (float)pkt[2];
  request_brake    = pkt[3];

  if (ros_com == 1U)
  {
    send_feedback_uart();
  }
}

/**
  * @brief Called for every received byte (USART2 interrupt).
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance != USART2)
  {
    return;
  }

  uint32_t now = HAL_GetTick();
  if (rx_idx != 0U && (now - last_rx_tick) > RX_GAP_RESET_MS)
  {
    rx_idx = 0;   /* re-synchronise after an incomplete packet */
  }
  last_rx_tick = now;

  rx_buf[rx_idx++] = rx_byte;
  if (rx_idx >= CMD_PACKET_LEN)
  {
    process_command(rx_buf);
    rx_idx = 0;
  }

  HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
}

/**
  * @brief Restart reception after a UART error (e.g. overrun or noise).
  */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART2)
  {
    rx_idx = 0;
    HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
  }
}

/**
  * @brief Start receiving ROS commands. Call once after the peripherals are initialised.
  */
void uart_init(void)
{
  rx_idx = 0;
  last_rx_tick = HAL_GetTick();
  HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
}
