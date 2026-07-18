#include "rtu.h"

S_UARTx sUART1;
S_FLAG_RECEIVE_MODBUS sFlagModBus;
S_MODBUS_TRANSMITTER sModbusTransmit;
S_MODBUS_RECEIVER sModbusReceive;
E_MODBUS_FUNCTION eFunctionCode;
uint8_t aModbusTransmitData[30];
S_RECIPE sRecipe;
char cReplyMessage[20];
void timer1_Reload(void)
{
    __HAL_TIM_SET_COUNTER(&htim1, 0);
}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART6)
    {
       
        HAL_UART_Receive_IT(&huart6, &sUART1.u8Receive, 1);
			
				if (sFlagModBus.bFlagReceived == true)
				{
						sFlagModBus.bFlagReceived = false;
				}
				if (sFlagModBus.bFlagReceived == false)
				{
					switch (sUART1.u8Index)
							{
									case 0:
											if (sUART1.u8Receive != '\0')
											{
													memset(sUART1.u8Buffer, 0, sizeof(sUART1.u8Buffer));

													sUART1.u8Buffer[sUART1.u8Index] = sUART1.u8Receive;

													sUART1.u8Index++;

													sFlagModBus.bFlagReceived = false;
											}
											break;

									default:
											if (sUART1.u8Index <= MODBUS_SERIAL_RX_BUFFER_SIZE)
											{
												sUART1.u8Buffer[sUART1.u8Index]= sUART1.u8Receive;
												sUART1.u8Index++;
												sFlagModBus.bFlagReceived = false;
											}
											else
											{
												sUART1.u8Index = 0;
												sFlagModBus.bFlagReceived = true;
											}
							break;
											
							}
						sFlagModBus.bFlagReceiving = true;
						timer1_Reload();
					}
		
		
		}	
		

}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)
    {
        if ((sFlagModBus.bFlagReceiving == true) && (sFlagModBus.bFlagReceived == false))
				{
						sFlagModBus.bFlagReceiving = false;
						sFlagModBus.bFlagReceived  = true;
				}
    }
}

uint16_t usMBCRC16(uint8_t *buffer, uint16_t buffer_length)
{
    uint8_t crc_hi = 0xFF; /* high CRC byte initialized */
    uint8_t crc_lo = 0xFF; /* low CRC byte initialized */
    unsigned int i; /* will index into CRC lookup */

    /* pass through message buffer */
    while (buffer_length--) {
        i = crc_hi ^ *buffer++; /* calculate the CRC  */
        crc_hi = crc_lo ^ table_crc_hi[i];
        crc_lo = table_crc_lo[i];
    }

    return (crc_hi << 8 | crc_lo);
}





int8_t Modbus_CheckFrame(uint8_t *DATA, uint16_t Length)
{
    uint16_t crcResult = (uint16_t)(DATA[Length - 2] << 8) |
                         (uint16_t)DATA[Length - 1];

    if(usMBCRC16(DATA, Length - 2) != crcResult)
    {
        return -1;
    }

    return 0;
}

uint8_t Modbus_UnpackageData(void)
{
    uint8_t u8FinishTask = 0;

    if (sFlagModBus.bFlagReceived == true)
    {
			
        if (Modbus_CheckFrame((uint8_t *)sUART1.u8Buffer,
                              sUART1.u8Index) == 0)
        {

            switch (sModbusReceive.u8Index)
            {
                case MODBUS_ADDRESS:
                    sModbusReceive.u8Address = sUART1.u8Buffer[0];
                    sModbusReceive.u8Index = MODBUS_FUNCTION;
                    break;

                case MODBUS_FUNCTION:
                    sModbusReceive.u8FunctionCode = sUART1.u8Buffer[1];
                    sModbusReceive.u8Index = MODBUS_DATA;
                    break;

                case MODBUS_DATA:
                    for (uint8_t i = 0; i < sUART1.u8Index - 4; i++)
                    {
                        sModbusReceive.aData[i] = sUART1.u8Buffer[i + 2];
                    }
					sModbusReceive.u16Length = (uint16_t) (sModbusReceive.aData[2] <<8)|(uint16_t)(sModbusReceive.aData[3]);
					sModbusReceive.u8Index = MODBUS_CRC;
					break;
				case MODBUS_CRC:
					sModbusReceive.aReceiveCRC[0] = sUART1.u8Buffer[sUART1.u8Index-2];
					sModbusReceive.aReceiveCRC[1] = sUART1.u8Buffer[sUART1.u8Index-1];
					u8FinishTask = true;
					sFlagModBus.bFlagReceived = false;
					sUART1.u8Index = 0;
					sModbusReceive.u8Index = MODBUS_ADDRESS;
					break;
				default: 
					sModbusReceive.u8Index = MODBUS_ADDRESS;
					break;
				}
      }
    }
	return u8FinishTask;
}

int8_t Modbus_TransmitData(uint8_t* aData, uint8_t Length)
{
    if (HAL_UART_Transmit(&huart6, aData, Length, 100) == HAL_OK)
    {
        return 0;   // Thành công
    }
    else
    {
        return -1;  // L?i
    }
}
int8_t OutputRead(uint8_t u8Output)
{
    int8_t u8ResultOutput = -1;

    switch (u8Output)
    {
        case 0:
            u8ResultOutput = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1);
            break;
   
    }

    return u8ResultOutput;
}
static void ReadCoil(uint16_t u16StartAddress, uint16_t u16CoilQuantity)
{
    uint8_t u8NumOfReg;

    // Tính s? byte d? li?u c?n tr? v?
    u8NumOfReg = (u16CoilQuantity + 7) / 8;

//    // Xóa d? li?u cu
    memset(sModbusTransmit.aData, 0, sizeof(sModbusTransmit.aData));

    // Byte Count
    sModbusTransmit.aData[0] = u8NumOfReg;

    // Ðóng gói tr?ng thái các coil
    for (uint16_t k = 0; k < u16CoilQuantity; k++)
    {
        
        uint8_t u8BitValue = OutputRead(k);    

        if (u8BitValue)
        {
            sModbusTransmit.aData[1 + (k / 8)] |= (1 << (k % 8));
        }
    }
}
void Modbus_PackageData(S_MODBUS_TRANSMITTER *SMBTransmit, uint8_t Length, uint8_t *aDatatoTransmit)
{
    uint16_t u16ResultCRC = 0;

   
    aDatatoTransmit[0] = SMBTransmit->u8Address;
    aDatatoTransmit[1] = SMBTransmit->u8FunctionCode;

    // Sao chép d? li?u c?n truy?n
    for (uint8_t i = 0; i < Length - 4; i++)
    {
        aDatatoTransmit[2 + i] = SMBTransmit->aData[i];
    }

    // Tính CRC16
    u16ResultCRC = usMBCRC16(aDatatoTransmit, Length - 2);

    // Ghi CRC vào cu?i gói tin
    aDatatoTransmit[Length - 1] = (uint8_t)(u16ResultCRC & 0x00FF);
    aDatatoTransmit[Length - 2] = (uint8_t)((u16ResultCRC >> 8) & 0x00FF);
	
}
void Modbus_ReadCoils()
{
    uint16_t u16StartAddress = 0;
    uint16_t u16CoilQuantity = 0;

    memset(aModbusTransmitData, 0, sizeof(aModbusTransmitData));

    sModbusTransmit.u8Address      = SLAVE_ADDRESS;
    sModbusTransmit.u8FunctionCode = FUNC_READ_COILS;

    u16StartAddress = ((uint16_t)sModbusReceive.aData[0] << 8 & 0xFF00) |
                      ((uint16_t)sModbusReceive.aData[1] & 0x00FF);

    u16CoilQuantity = ((uint16_t)sModbusReceive.aData[2] << 8 & 0xFF00) |
                      ((uint16_t)sModbusReceive.aData[3] & 0x00FF);

    // if u16CoilQuantity % 8 != 0 -> add u16CoilQuantity by 1
    sModbusTransmit.u16Length = (u16CoilQuantity + 7 )/ 8;

    
    ReadCoil(u16StartAddress, u16CoilQuantity);
		
    
		Modbus_PackageData(&sModbusTransmit, 5 + sModbusTransmit.u16Length, aModbusTransmitData);

		Modbus_TransmitData(aModbusTransmitData, 5 + sModbusTransmit.u16Length);

    HAL_Delay(5);
}

void Modbus_WriteSingleCoil(void)
{
    uint16_t u16OutputAddress = 0;
    uint16_t u16DataControl   = 0;
		
		memset(aModbusTransmitData, 0, sizeof(aModbusTransmitData));
    
    sModbusTransmit.u8Address      = SLAVE_ADDRESS;
    sModbusTransmit.u8FunctionCode = FUNC_WRITE_SINGLE_COIL;

    
    u16OutputAddress = (((uint16_t)sModbusReceive.aData[0] << 8) & 0xFF00) |
                       ((uint16_t)sModbusReceive.aData[1] & 0x00FF);

    
    u16DataControl   = (((uint16_t)sModbusReceive.aData[2] << 8) & 0xFF00) |
                       ((uint16_t)sModbusReceive.aData[3] & 0x00FF);

    if (u16DataControl == 0xFF00)   // Coil ON
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);

        sModbusTransmit.aData[0] = (uint8_t)((u16OutputAddress >> 8) & 0x00FF);
        sModbusTransmit.aData[1] = (uint8_t)(u16OutputAddress & 0x00FF);
        sModbusTransmit.aData[2] = 0xFF;
        sModbusTransmit.aData[3] = 0x00;
    }
    else if (u16DataControl == 0x0000)   // Coil OFF
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);

        sModbusTransmit.aData[0] = (uint8_t)((u16OutputAddress >> 8) & 0x00FF);
        sModbusTransmit.aData[1] = (uint8_t)(u16OutputAddress & 0x00FF);
        sModbusTransmit.aData[2] = 0x00;
        sModbusTransmit.aData[3] = 0x00;
    }

    Modbus_PackageData(&sModbusTransmit, 8, aModbusTransmitData);
    Modbus_TransmitData(aModbusTransmitData, 8);
    HAL_Delay(5);
}

static void SendingMsgToHMI(void)
{
		memset(cReplyMessage, '\0', sizeof(cReplyMessage));
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1))
    {
        char msg[] = "PA1 HIGH";
        strcpy(cReplyMessage, msg);
    }else
		{
			char msg[] = "PA1 LOW";
      strcpy(cReplyMessage, msg);
		}

    for (uint8_t i = 0; i < 20; i += 2)
    {
        sModbusTransmit.aData[i+2] = (uint8_t)cReplyMessage[i];
        sModbusTransmit.aData[i+1] = (uint8_t)cReplyMessage[i+1];
    }
}

static void ReadInputRegister(uint16_t u16Address, uint8_t u8Quantity)
{

    // uint16_t u16Addr = 30001 + u16Address;

    switch (u16Address)
    {

        case 2:
            sModbusTransmit.aData[0] = u8Quantity * 2;
            SendingMsgToHMI();
            break;

        default:
            break;
    }
}
void Modbus_ReadInputRegister(void)
{
    uint16_t u16StartAddress = 0;
    uint16_t u16AIQuantity = 0;

    memset(aModbusTransmitData, 0, sizeof(aModbusTransmitData));

    sModbusTransmit.u8Address      = SLAVE_ADDRESS;
    sModbusTransmit.u8FunctionCode = FUNC_READ_INPUT_REGISTERS;

    sModbusTransmit.u16Length = sModbusReceive.u16Length * 2;

    u16StartAddress = ((uint16_t)sModbusReceive.aData[0] << 8) |((uint16_t)sModbusReceive.aData[1]);

    u16AIQuantity = ((uint16_t)sModbusReceive.aData[2] << 8) |((uint16_t)sModbusReceive.aData[3]);

    ReadInputRegister(u16StartAddress, u16AIQuantity);

    Modbus_PackageData(&sModbusTransmit,5 + sModbusTransmit.u16Length, aModbusTransmitData);

    Modbus_TransmitData(aModbusTransmitData, 5 + sModbusTransmit.u16Length);

    HAL_Delay(5);
}
static void ReadHoldingRegister(uint16_t u16Address, uint8_t u8Quantity)
{
    uint16_t u16TempValue = 0x0000;

    // uint16_t u16Addr = 40001 + u16Address;

    switch (u16Address)
    {
        case 0:
            // sModbusTransmit.aData[0] = (uint8_t)(u16Address & 0x00FF);
            sModbusTransmit.aData[0] = u8Quantity * 2;

            u16TempValue = (uint16_t)(rand() % 65536);

            sModbusTransmit.aData[1] = (uint8_t)((u16TempValue >> 8) & 0x00FF);
            sModbusTransmit.aData[2] = (uint8_t)(u16TempValue & 0x00FF);
            break;

        

        default:
            break;
    }
}
void Modbus_ReadHoldingRegister(void)
{
    uint16_t u16StartAddress = 0;
    uint16_t u16AIQuantity = 0;

    memset(aModbusTransmitData, 0, sizeof(aModbusTransmitData));

    sModbusTransmit.u8Address      = SLAVE_ADDRESS;
    sModbusTransmit.u8FunctionCode = FUNC_READ_HOLDING_REGISTERS;

    sModbusTransmit.u16Length = sModbusReceive.u16Length * 2;

    u16StartAddress = ((uint16_t)sModbusReceive.aData[0] << 8) |((uint16_t)sModbusReceive.aData[1]);

    u16AIQuantity = ((uint16_t)sModbusReceive.aData[2] << 8) |((uint16_t)sModbusReceive.aData[3]);

    ReadHoldingRegister(u16StartAddress, u16AIQuantity);

    Modbus_PackageData(&sModbusTransmit,5 + sModbusTransmit.u16Length, aModbusTransmitData);

    Modbus_TransmitData(aModbusTransmitData, 5 + sModbusTransmit.u16Length);

    HAL_Delay(5);
}
static void ReadDiscreteInput(uint16_t u16StartAddress, uint16_t u16CoilQuantity)
{
    uint8_t u8NumOfReg;

    // Tính s? byte d? li?u c?n tr? v?
    u8NumOfReg = (u16CoilQuantity + 7) / 8;

//    // Xóa d? li?u cu
    memset(sModbusTransmit.aData, 0, sizeof(sModbusTransmit.aData));

    // Byte Count
    sModbusTransmit.aData[0] = u8NumOfReg;

    // Ðóng gói tr?ng thái các coil
    for (uint16_t k = 0; k < u16CoilQuantity; k++)
    {
        
        uint8_t u8BitValue = OutputRead(k);    

        if (u8BitValue)
        {
            sModbusTransmit.aData[1 + (k / 8)] |= (1 << (k % 8));
        }
    }
}
void Modbus_ReadDiscreteInput(void)
{
    uint16_t u16StartAddress = 0;
    uint16_t u16InputQuantity = 0;

    memset(aModbusTransmitData, 0, sizeof(aModbusTransmitData));

    sModbusTransmit.u8Address = SLAVE_ADDRESS;
    sModbusTransmit.u8FunctionCode = FUNC_READ_DISCRETE_INPUT;

    u16StartAddress = ((uint16_t)sModbusReceive.aData[0] << 8 & 0xFF00) |
                      ((uint16_t)sModbusReceive.aData[1] & 0x00FF);

    u16InputQuantity = ((uint16_t)sModbusReceive.aData[2] << 8 & 0xFF00) |
                       ((uint16_t)sModbusReceive.aData[3] & 0x00FF);

    sModbusTransmit.u16Length = (u16InputQuantity + 7 )/ 8;

    ReadDiscreteInput(u16StartAddress, u16InputQuantity);

    Modbus_PackageData(&sModbusTransmit, 5 + sModbusTransmit.u16Length, aModbusTransmitData);
    Modbus_TransmitData(aModbusTransmitData, 5 + sModbusTransmit.u16Length);
    HAL_Delay(5);
}
static void WriteMultipleRegister(uint16_t u16Address, uint16_t u16SetValue)
{
    switch (u16Address)
    {
        case 1:
            sRecipe.u16Temperature = u16SetValue;
						HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
            break;
				case 2:
            sRecipe.u16Humidity = u16SetValue;
						break;

        default:
            break;
    }
}
void Modbus_WriteMultipleRegister(void)
{
    uint16_t u16RegAddress   = 0;
    uint16_t u16RegValue     = 0;
    uint16_t u16RegQuantity  = 0;
    uint8_t  u8ByteCount     = 0;

    sModbusTransmit.u8Address      = SLAVE_ADDRESS;
    sModbusTransmit.u8FunctionCode = FUNC_WRITE_MULTIPLE_REGISTERS;

    u16RegAddress = (((uint16_t)sModbusReceive.aData[0] << 8) & 0xFF00) |
                    ((uint16_t)sModbusReceive.aData[1] & 0x00FF);

    u16RegQuantity = (((uint16_t)sModbusReceive.aData[2] << 8) & 0xFF00) |
                     ((uint16_t)sModbusReceive.aData[3] & 0x00FF);

    u8ByteCount = sModbusReceive.aData[4];

    for (uint8_t i = 0; i < u8ByteCount / 2; i++)
    {
        u16RegValue = (((uint16_t)sModbusReceive.aData[2 * i + 5] << 8) & 0xFF00) |
                      ((uint16_t)sModbusReceive.aData[2 * i + 6] & 0x00FF);

        WriteMultipleRegister(u16RegAddress + i, u16RegValue);

        u16RegQuantity = u16RegQuantity - 2;
        if (u16RegQuantity == 0)
        {
            break;
        }
    }
	
    sModbusTransmit.aData[0] = (uint8_t)((u16RegAddress >> 8) & 0x00FF);
    sModbusTransmit.aData[1] = (uint8_t)(u16RegAddress & 0x00FF);
    sModbusTransmit.aData[2] = (uint8_t)((u16RegQuantity >> 8) & 0x00FF);
    sModbusTransmit.aData[3] = (uint8_t)(u16RegQuantity & 0x00FF);

    Modbus_PackageData(&sModbusTransmit, 8, aModbusTransmitData);
    Modbus_TransmitData(aModbusTransmitData, 8);
}
void Modbus_ProcessData(S_MODBUS_RECEIVER *sMBProcessData)
{
    switch (sMBProcessData->u8Address)
    {
        case SLAVE_ADDRESS:
            switch (sMBProcessData->u8FunctionCode)
            {
                case FUNC_READ_COILS:
                    Modbus_ReadCoils(); // có the thay doi nhu kich relay  
                    break;

                case FUNC_READ_DISCRETE_INPUT:
                    Modbus_ReadDiscreteInput(); // khong the chu dong thay doi nhu trang thai nut nhan cam bien quang
                    break;

                case FUNC_READ_HOLDING_REGISTERS:
                    Modbus_ReadHoldingRegister(); // cac thanh ghi doc va ghi duoc nhu thong so cai dat
                    break;

                case FUNC_READ_INPUT_REGISTERS:
                    Modbus_ReadInputRegister(); // cac thanh ghi doc nhu cam bien
                    break;
				
								case FUNC_WRITE_SINGLE_COIL:
									Modbus_WriteSingleCoil();
							
								case FUNC_WRITE_MULTIPLE_COILS:
									break;
								
								case FUNC_WRITE_MULTIPLE_REGISTERS:
									Modbus_WriteMultipleRegister();
									break;
								
								default:
									break;
            }
			break;
			default:
			break;
           
    }
}

