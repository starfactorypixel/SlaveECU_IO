#pragma once
#include <DrakePinD.hpp>
#include <CANLibrary.h>
#include <CanObj/CanBlockInfo.hpp>
#include <CanObj/CanBlockCfg.hpp>
#include "CanObj/CanOutPort.hpp"
#include <CanObj/CanInfoParamFunc.hpp>
#include <CanObj/CanStreamObj.hpp>
#include "CanObj/CanWS2812.hpp"
#include "CANFunc.h"

extern CAN_HandleTypeDef hcan;
extern bool HAL_CAN_Send(can_object_id_t id, uint8_t *data, uint8_t length);

namespace CANLib
{
	static constexpr uint8_t CFG_CANObjectsCount = 22;
	static constexpr uint8_t CFG_CANFrameBufferSize = 16;
	static constexpr uint16_t CAN_BASE_ID = 0x0160;
	
	DrakePinD can_rs({GPIOA, GPIO_PIN_15}, DrakePin::OutputOpenDrain, DrakePin::High);
	
	CANManager<22> can_manager(&HAL_CAN_Send, &HAL_GetTick, &OnInterruptCtrl);

	CanBlockInfo obj_block_info(CAN_BASE_ID+0, OnStaticInfoReq, OnDynamicInfoReq);
	CanBlockCfg obj_block_cfg(CAN_BASE_ID+1, &OnCfgSaveReset, block_cfg_table, block_cfg_table_count);
	CanOutPort obj_out_1(CAN_BASE_ID+4, Outputs::PORT_1);
	CanOutPort obj_out_2(CAN_BASE_ID+5, Outputs::PORT_2);
	CanOutPort obj_out_3(CAN_BASE_ID+6, Outputs::PORT_3);
	CanOutPort obj_out_4(CAN_BASE_ID+7, Outputs::PORT_4);
	CanOutPort obj_out_5(CAN_BASE_ID+8, Outputs::PORT_5);
	CanOutPort obj_out_6(CAN_BASE_ID+9, Outputs::PORT_6);
	CanOutPort obj_out_7(CAN_BASE_ID+10, Outputs::PORT_7);
	CanOutPort obj_out_8(CAN_BASE_ID+11, Outputs::PORT_Hi);

	template <Analog::port_mux_t port> 
	uint16_t GetPortMv()
	{
		uint16_t adc = Analog::GetMuxValue(port);
		uint16_t mv = Analog::VoltCalcInput.GetmV(adc);
		return mv;
	}

	CanInfoParamFunc<uint16_t> obj_in_1(CAN_BASE_ID+12, 125, GetPortMv<Analog::PORT_IN1>);
	CanInfoParamFunc<uint16_t> obj_in_2(CAN_BASE_ID+13, 125, GetPortMv<Analog::PORT_IN2>);
	CanInfoParamFunc<uint16_t> obj_in_3(CAN_BASE_ID+14, 125, GetPortMv<Analog::PORT_IN3>);
	CanInfoParamFunc<uint16_t> obj_in_4(CAN_BASE_ID+15, 125, GetPortMv<Analog::PORT_IN4>);
	CanInfoParamFunc<uint16_t> obj_in_5(CAN_BASE_ID+16, 125, GetPortMv<Analog::PORT_IN5>);
	CanInfoParamFunc<uint16_t> obj_in_6(CAN_BASE_ID+17, 125, GetPortMv<Analog::PORT_IN6>);
	CanInfoParamFunc<uint16_t> obj_in_7(CAN_BASE_ID+18, 125, GetPortMv<Analog::PORT_IN7>);
	CanInfoParamFunc<uint16_t> obj_in_8(CAN_BASE_ID+19, 125, GetPortMv<Analog::PORT_IN8>);
	
	CanStreamObj<int8_t, 16> obj_temperature(CAN_BASE_ID+20, OneWireTSensor::NO_VALID_TEMP8);
	CanWS2812 obj_led_ctrl(CAN_BASE_ID+21);
	
	
	void SoftEventOutputs(backevent_type_t type, uint8_t port, uint16_t val)
	{
		switch(port)
		{
			case Outputs::PORT_1:  obj_out_1.SoftEvent(type, val); break;
			case Outputs::PORT_2:  obj_out_2.SoftEvent(type, val); break;
			case Outputs::PORT_3:  obj_out_3.SoftEvent(type, val); break;
			case Outputs::PORT_4:  obj_out_4.SoftEvent(type, val); break;
			case Outputs::PORT_5:  obj_out_5.SoftEvent(type, val); break;
			case Outputs::PORT_6:  obj_out_6.SoftEvent(type, val); break;
			case Outputs::PORT_7:  obj_out_7.SoftEvent(type, val); break;
			case Outputs::PORT_Hi: obj_out_8.SoftEvent(type, val); break;
		}
	}

	
	
	void CAN_Enable()
	{
		HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING | CAN_IT_ERROR | CAN_IT_BUSOFF | CAN_IT_LAST_ERROR_CODE | CAN_IT_TX_MAILBOX_EMPTY);
		HAL_CAN_Start(&hcan);
		
		can_rs.Off();
		
		return;
	}
	
	void CAN_Disable()
	{
		HAL_CAN_DeactivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING | CAN_IT_ERROR | CAN_IT_BUSOFF | CAN_IT_LAST_ERROR_CODE | CAN_IT_TX_MAILBOX_EMPTY);
		HAL_CAN_Stop(&hcan);
		
		can_rs.On();
		
		return;
	}
	
	inline void Setup()
	{
		can_rs.Init();
		
		//obj_block_info.SetSN(About::sn);
		// Необходимо чтобы ДО этого вызова структура возможностей уже была заполенна
		//obj_block_info.SetFeatures(About::features);
		
		can_manager.AddObject(obj_block_info);
		can_manager.AddObject(obj_block_cfg);
		can_manager.AddObject(obj_out_1);
		can_manager.AddObject(obj_out_2);
		can_manager.AddObject(obj_out_3);
		can_manager.AddObject(obj_out_4);
		can_manager.AddObject(obj_out_5);
		can_manager.AddObject(obj_out_6);
		can_manager.AddObject(obj_out_7);
		can_manager.AddObject(obj_out_8);
		can_manager.AddObject(obj_in_1);
		can_manager.AddObject(obj_in_2);
		can_manager.AddObject(obj_in_3);
		can_manager.AddObject(obj_in_4);
		can_manager.AddObject(obj_in_5);
		can_manager.AddObject(obj_in_6);
		can_manager.AddObject(obj_in_7);
		can_manager.AddObject(obj_in_8);
		can_manager.AddObject(obj_temperature);
		can_manager.AddObject(obj_led_ctrl);
		
		CAN_Enable();
		
		return;
	}

	inline void Loop(uint32_t &current_time)
	{
		can_manager.Processing(/*current_time*/);

		// При выходе обновляем время
		current_time = HAL_GetTick();
		
		return;
	}
}

IBlockInfoSender &BlockInfoSender = CANLib::obj_block_info;
ICanStream &CanTempStream = CANLib::obj_temperature;
