#include "MCP2515.h"

extern SPI_HandleTypeDef hspi1;

mcp_t mcp;

void ornek_baslat(void)
{
	mcp.hspi = &hspi1;

	while(mcp2515_init(&mcp, normal, low_speed_125kb, filter_accept_all) != 1)
	{
		HAL_Delay(500);
	}
}

void ornek_gonder(void)
{
	uint8_t veri[2] = {1, 2};

	mcp_send_message(&mcp, 0x123, veri, 2);
}

uint8_t ornek_al(uint8_t *veri)
{
	if(mcp_receive_message(&mcp) != 1 || mcp.receive_id != 0x123)
		return 0;

	for(uint8_t i = 0; i < mcp.receive_lenght; i++)
		veri[i] = mcp.receive_data[i];

	return mcp.receive_lenght;
}
