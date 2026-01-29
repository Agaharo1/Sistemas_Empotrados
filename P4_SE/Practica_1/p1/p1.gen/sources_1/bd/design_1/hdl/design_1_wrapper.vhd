--Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
--Copyright 2022-2023 Advanced Micro Devices, Inc. All Rights Reserved.
----------------------------------------------------------------------------------
--Tool Version: Vivado v.2023.1 (win64) Build 3865809 Sun May  7 15:05:29 MDT 2023
--Date        : Wed Nov 12 15:13:32 2025
--Host        : PORTATIL running 64-bit major release  (build 9200)
--Command     : generate_target design_1_wrapper.bd
--Design      : design_1_wrapper
--Purpose     : IP block netlist
----------------------------------------------------------------------------------
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
library UNISIM;
use UNISIM.VCOMPONENTS.ALL;
entity design_1_wrapper is
  port (
    col_clk : out STD_LOGIC;
    col_serial_out : out STD_LOGIC;
    conv_addr : out STD_LOGIC_VECTOR ( 2 downto 0 );
    conv_ale : out STD_LOGIC;
    conv_clk : out STD_LOGIC;
    conv_data : in STD_LOGIC_VECTOR ( 7 downto 0 );
    conv_eoc : in STD_LOGIC;
    conv_oe : out STD_LOGIC;
    conv_start : out STD_LOGIC;
    reset : in STD_LOGIC;
    reset2_out : out STD_LOGIC;
    reset_out : out STD_LOGIC;
    row_clk : out STD_LOGIC;
    row_serial_out : out STD_LOGIC;
    sys_clock : in STD_LOGIC;
    usb_uart_rxd : in STD_LOGIC;
    usb_uart_txd : out STD_LOGIC
  );
end design_1_wrapper;

architecture STRUCTURE of design_1_wrapper is
  component design_1 is
  port (
    usb_uart_rxd : in STD_LOGIC;
    usb_uart_txd : out STD_LOGIC;
    sys_clock : in STD_LOGIC;
    reset : in STD_LOGIC;
    col_clk : out STD_LOGIC;
    col_serial_out : out STD_LOGIC;
    reset2_out : out STD_LOGIC;
    reset_out : out STD_LOGIC;
    row_clk : out STD_LOGIC;
    row_serial_out : out STD_LOGIC;
    conv_addr : out STD_LOGIC_VECTOR ( 2 downto 0 );
    conv_ale : out STD_LOGIC;
    conv_clk : out STD_LOGIC;
    conv_data : in STD_LOGIC_VECTOR ( 7 downto 0 );
    conv_eoc : in STD_LOGIC;
    conv_oe : out STD_LOGIC;
    conv_start : out STD_LOGIC
  );
  end component design_1;
begin
design_1_i: component design_1
     port map (
      col_clk => col_clk,
      col_serial_out => col_serial_out,
      conv_addr(2 downto 0) => conv_addr(2 downto 0),
      conv_ale => conv_ale,
      conv_clk => conv_clk,
      conv_data(7 downto 0) => conv_data(7 downto 0),
      conv_eoc => conv_eoc,
      conv_oe => conv_oe,
      conv_start => conv_start,
      reset => reset,
      reset2_out => reset2_out,
      reset_out => reset_out,
      row_clk => row_clk,
      row_serial_out => row_serial_out,
      sys_clock => sys_clock,
      usb_uart_rxd => usb_uart_rxd,
      usb_uart_txd => usb_uart_txd
    );
end STRUCTURE;
