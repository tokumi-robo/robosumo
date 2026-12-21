EESchema Schematic File Version 4
EELAYER 30 0
EELAYER END
$Descr A3 16535 11693
encoding utf-8
Sheet 2 3
Title ""
Date ""
Rev ""
Comp ""
Comment1 ""
Comment2 ""
Comment3 ""
Comment4 ""
$EndDescr
Wire Wire Line
	3150 8100 3625 8100
Connection ~ 3625 9000
Wire Wire Line
	3150 9000 3625 9000
$Comp
L 64PWM-rescue:SI8640EC-B-IS1-digital_Isolator U?
U 1 1 65C8DC2D
P 1650 8300
AR Path="/646793A7/65C8DC2D" Ref="U?"  Part="1" 
AR Path="/65C8DC2D" Ref="U?"  Part="1" 
AR Path="/658A5421/65C8DC2D" Ref="U5"  Part="1" 
F 0 "U5" H 2400 8650 60  0000 C CNN
F 1 "SI8640EC-B-IS1" H 2400 8550 60  0000 C CNN
F 2 "ふっと:SI8640EC-B-IS1" H 2850 8540 60  0001 C CNN
F 3 "" H 1650 8300 60  0000 C CNN
	1    1650 8300
	1    0    0    -1  
$EndComp
Text GLabel 3750 8700 2    50   Output ~ 0
PWM_A
Text GLabel 3750 8800 2    50   Output ~ 0
PHASE_A
NoConn ~ 1650 8900
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DC36
P 3625 9100
AR Path="/646793A7/65C8DC36" Ref="#PWR?"  Part="1" 
AR Path="/65C8DC36" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DC36" Ref="#PWR084"  Part="1" 
F 0 "#PWR084" H 3625 8900 50  0001 C CNN
F 1 "GNDPWR" H 3629 8946 50  0000 C CNN
F 2 "" H 3625 9050 50  0001 C CNN
F 3 "" H 3625 9050 50  0001 C CNN
	1    3625 9100
	1    0    0    -1  
$EndComp
Wire Wire Line
	3150 8400 3625 8400
Wire Wire Line
	3625 8400 3625 9000
Wire Wire Line
	3150 8100 3150 8300
$Comp
L SMMD_ver.2.0-rescue:GND-power #PWR?
U 1 1 65C8DC3F
P 1250 9050
AR Path="/5F0EAF7B/65C8DC3F" Ref="#PWR?"  Part="1" 
AR Path="/65C8DC3F" Ref="#PWR?"  Part="1" 
AR Path="/646793A7/65C8DC3F" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DC3F" Ref="#PWR072"  Part="1" 
F 0 "#PWR072" H 1250 8800 50  0001 C CNN
F 1 "GND" H 1255 8877 50  0000 C CNN
F 2 "" H 1250 9050 50  0001 C CNN
F 3 "" H 1250 9050 50  0001 C CNN
	1    1250 9050
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:+5V-power #PWR?
U 1 1 65C8DC45
P 1650 7950
AR Path="/646793A7/65C8DC45" Ref="#PWR?"  Part="1" 
AR Path="/65C8DC45" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DC45" Ref="#PWR075"  Part="1" 
F 0 "#PWR075" H 1650 7800 50  0001 C CNN
F 1 "+5V" H 1665 8123 50  0000 C CNN
F 2 "" H 1650 7950 50  0001 C CNN
F 3 "" H 1650 7950 50  0001 C CNN
	1    1650 7950
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DC4B
P 1250 8250
AR Path="/646793A7/65C8DC4B" Ref="C?"  Part="1" 
AR Path="/65C8DC4B" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DC4B" Ref="C24"  Part="1" 
F 0 "C24" H 1425 8225 50  0000 L CNN
F 1 "0.1u " H 1325 8150 50  0000 L CNN
F 2 "Capacitor_SMD:C_0603_1608Metric" H 1288 8100 50  0001 C CNN
F 3 "~" H 1250 8250 50  0001 C CNN
	1    1250 8250
	-1   0    0    -1  
$EndComp
Wire Wire Line
	1250 8400 1250 9000
Wire Wire Line
	3150 8700 3750 8700
Wire Wire Line
	3150 8800 3750 8800
Text Notes 2000 9300 0    50   ~ 0
Digital_Isolator
Wire Wire Line
	1250 9050 1250 9000
Connection ~ 1250 9000
Wire Wire Line
	3625 9000 3625 9100
Text Notes 900  6250 0    197  ~ 39
DCDC_Converter
$Comp
L SMMD_ver.2.0-rescue:CP-Device C?
U 1 1 65C8DC66
P 2125 4350
AR Path="/646E8716/65C8DC66" Ref="C?"  Part="1" 
AR Path="/65C8DC66" Ref="C?"  Part="1" 
AR Path="/646793A7/65C8DC66" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DC66" Ref="C25"  Part="1" 
F 0 "C25" H 1825 4400 50  0000 L CNN
F 1 "100u" H 1825 4325 50  0000 L CNN
F 2 "Capacitor_THT:CP_Radial_D8.0mm_P5.00mm" H 2163 4200 50  0001 C CNN
F 3 "~" H 2125 4350 50  0001 C CNN
	1    2125 4350
	-1   0    0    1   
$EndComp
$Comp
L SMMD_ver.2.0-rescue:GND-power #PWR?
U 1 1 65C8DC6C
P 2125 5700
AR Path="/62C2CE4F/65C8DC6C" Ref="#PWR?"  Part="1" 
AR Path="/65C8DC6C" Ref="#PWR?"  Part="1" 
AR Path="/624D0384/65C8DC6C" Ref="#PWR?"  Part="1" 
AR Path="/646E8716/65C8DC6C" Ref="#PWR?"  Part="1" 
AR Path="/646793A7/65C8DC6C" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DC6C" Ref="#PWR076"  Part="1" 
F 0 "#PWR076" H 2125 5450 50  0001 C CNN
F 1 "GND" H 2130 5527 50  0000 C CNN
F 2 "" H 2125 5700 50  0001 C CNN
F 3 "" H 2125 5700 50  0001 C CNN
	1    2125 5700
	1    0    0    -1  
$EndComp
Text GLabel 2500 3950 0    50   Input ~ 0
Battery+
Text GLabel 1825 4200 0    50   Input ~ 0
Battery-
$Comp
L SMMD_ver.2.0-rescue:Conn_01x02-Connector_Generic J?
U 1 1 65C8DC74
P 1625 2550
AR Path="/646E8716/65C8DC74" Ref="J?"  Part="1" 
AR Path="/65C8DC74" Ref="J?"  Part="1" 
AR Path="/646793A7/65C8DC74" Ref="J?"  Part="1" 
AR Path="/658A5421/65C8DC74" Ref="J24"  Part="1" 
F 0 "J24" H 1705 2542 50  0000 L CNN
F 1 "Lipo" H 1705 2451 50  0000 L CNN
F 2 "ふっと:AMASS_XT60PW-M" H 1625 2550 50  0001 C CNN
F 3 "~" H 1625 2550 50  0001 C CNN
	1    1625 2550
	1    0    0    -1  
$EndComp
Text GLabel 1325 2550 0    50   Output ~ 0
Battery+
Text GLabel 1325 2650 0    50   Output ~ 0
Battery-
Wire Wire Line
	1325 2550 1425 2550
Wire Wire Line
	1325 2650 1425 2650
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DC7E
P 1425 3100
AR Path="/646E8716/65C8DC7E" Ref="#PWR?"  Part="1" 
AR Path="/65C8DC7E" Ref="#PWR?"  Part="1" 
AR Path="/646793A7/65C8DC7E" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DC7E" Ref="#PWR074"  Part="1" 
F 0 "#PWR074" H 1425 2900 50  0001 C CNN
F 1 "GNDPWR" H 1429 2946 50  0000 C CNN
F 2 "" H 1425 3050 50  0001 C CNN
F 3 "" H 1425 3050 50  0001 C CNN
	1    1425 3100
	1    0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:PWR_FLAG-power #FLG?
U 1 1 65C8DC84
P 3100 2525
AR Path="/646E8716/65C8DC84" Ref="#FLG?"  Part="1" 
AR Path="/65C8DC84" Ref="#FLG?"  Part="1" 
AR Path="/646793A7/65C8DC84" Ref="#FLG?"  Part="1" 
AR Path="/658A5421/65C8DC84" Ref="#FLG02"  Part="1" 
F 0 "#FLG02" H 3100 2600 50  0001 C CNN
F 1 "PWR_FLAG" H 3100 2698 50  0000 C CNN
F 2 "" H 3100 2525 50  0001 C CNN
F 3 "~" H 3100 2525 50  0001 C CNN
	1    3100 2525
	1    0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:PWR_FLAG-power #FLG?
U 1 1 65C8DC8A
P 2150 2525
AR Path="/646E8716/65C8DC8A" Ref="#FLG?"  Part="1" 
AR Path="/65C8DC8A" Ref="#FLG?"  Part="1" 
AR Path="/646793A7/65C8DC8A" Ref="#FLG?"  Part="1" 
AR Path="/658A5421/65C8DC8A" Ref="#FLG01"  Part="1" 
F 0 "#FLG01" H 2150 2600 50  0001 C CNN
F 1 "PWR_FLAG" H 2150 2698 50  0000 C CNN
F 2 "" H 2150 2525 50  0001 C CNN
F 3 "~" H 2150 2525 50  0001 C CNN
	1    2150 2525
	1    0    0    -1  
$EndComp
Connection ~ 1425 2550
Connection ~ 1425 2650
Text GLabel 3750 8600 2    50   Output ~ 0
PHASE_B
Text GLabel 3750 8500 2    50   Output ~ 0
PWM_B
Wire Wire Line
	3150 8500 3750 8500
Wire Wire Line
	3150 8600 3750 8600
Wire Wire Line
	3150 8100 3150 7950
$Comp
L SMMD_ver.2.0-rescue:+5V-power #PWR?
U 1 1 65C8DCAB
P 3150 7950
AR Path="/646793A7/65C8DCAB" Ref="#PWR?"  Part="1" 
AR Path="/65C8DCAB" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DCAB" Ref="#PWR083"  Part="1" 
F 0 "#PWR083" H 3150 7800 50  0001 C CNN
F 1 "+5V" H 3165 8123 50  0000 C CNN
F 2 "" H 3150 7950 50  0001 C CNN
F 3 "" H 3150 7950 50  0001 C CNN
	1    3150 7950
	-1   0    0    -1  
$EndComp
Text Notes 1250 9825 0    197  ~ 39
Digital_Isolator
Text Notes 5800 9825 0    197  ~ 39
Gate_driver_B
Text Notes 12425 9775 0    197  ~ 39
Bridge_B
Connection ~ 3150 8100
Wire Wire Line
	7525 7975 7575 7975
Wire Wire Line
	7525 7875 7825 7875
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DD1F
P 7725 8950
AR Path="/646793A7/65C8DD1F" Ref="#PWR?"  Part="1" 
AR Path="/65C8DD1F" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DD1F" Ref="#PWR093"  Part="1" 
F 0 "#PWR093" H 7725 8750 50  0001 C CNN
F 1 "GNDPWR" H 7729 8796 50  0000 C CNN
F 2 "" H 7725 8900 50  0001 C CNN
F 3 "" H 7725 8900 50  0001 C CNN
	1    7725 8950
	-1   0    0    -1  
$EndComp
Wire Wire Line
	7725 8925 7725 8950
Wire Wire Line
	7725 8275 7525 8275
Connection ~ 7725 8275
Wire Wire Line
	7725 8625 7725 8575
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DD29
P 7725 8775
AR Path="/646793A7/65C8DD29" Ref="C?"  Part="1" 
AR Path="/65C8DD29" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DD29" Ref="C33"  Part="1" 
F 0 "C33" H 7610 8729 50  0000 R CNN
F 1 "0.1u 50V" H 7610 8820 50  0000 R CNN
F 2 "Capacitor_SMD:C_0603_1608Metric" H 7763 8625 50  0001 C CNN
F 3 "~" H 7725 8775 50  0001 C CNN
	1    7725 8775
	-1   0    0    1   
$EndComp
Connection ~ 9000 7775
Wire Wire Line
	9000 7775 9000 7725
$Comp
L SMMD_ver.2.0-rescue:TestPoint-Connector VREGB?
U 1 1 65C8DD31
P 9000 7725
AR Path="/646793A7/65C8DD31" Ref="VREGB?"  Part="1" 
AR Path="/65C8DD31" Ref="VREGB?"  Part="1" 
AR Path="/658A5421/65C8DD31" Ref="VREGB1"  Part="1" 
F 0 "VREGB1" H 9058 7843 50  0000 L CNN
F 1 "bt" H 9050 7725 50  0000 L CNN
F 2 "ふっと:Test Point" H 9200 7725 50  0001 C CNN
F 3 "~" H 9200 7725 50  0001 C CNN
	1    9000 7725
	1    0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:TestPoint-Connector TP?
U 1 1 65C8DD37
P 4725 6950
AR Path="/646793A7/65C8DD37" Ref="TP?"  Part="1" 
AR Path="/65C8DD37" Ref="TP?"  Part="1" 
AR Path="/658A5421/65C8DD37" Ref="TP2"  Part="1" 
F 0 "TP2" H 4783 7068 50  0000 L CNN
F 1 "V5_B" H 4775 6950 50  0000 L CNN
F 2 "ふっと:Test Point" H 4925 6950 50  0001 C CNN
F 3 "~" H 4925 6950 50  0001 C CNN
	1    4725 6950
	1    0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:Jumper_NO_Small-Device JP?
U 1 1 65C8DD3D
P 5200 7175
AR Path="/646793A7/65C8DD3D" Ref="JP?"  Part="1" 
AR Path="/65C8DD3D" Ref="JP?"  Part="1" 
AR Path="/658A5421/65C8DD3D" Ref="JP2"  Part="1" 
F 0 "JP2" H 5025 7125 50  0000 C CNN
F 1 "dead_6us" H 5225 7050 50  0000 C CNN
F 2 "Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm" H 5200 7175 50  0001 C CNN
F 3 "~" H 5200 7175 50  0001 C CNN
	1    5200 7175
	1    0    0    -1  
$EndComp
Text GLabel 11275 8475 0    50   Input ~ 0
GLA_B
Text GLabel 15575 7525 2    50   Input ~ 0
GHB_B
Text GLabel 15575 8475 2    50   Input ~ 0
GLB_B
Text GLabel 15625 7975 2    50   Input ~ 0
SB_B
Text GLabel 11275 8150 0    50   Input ~ 0
SA_B
Text GLabel 11275 7525 0    50   Input ~ 0
GHA_B
$Comp
L 64PWM-rescue:IRFS7730-FET-Rev.α_Atmega64-rescue U?
U 1 1 65C8DD49
P 14375 8125
AR Path="/646793A7/65C8DD49" Ref="U?"  Part="1" 
AR Path="/65C8DD49" Ref="U?"  Part="1" 
AR Path="/658A5421/65C8DD49" Ref="U12"  Part="1" 
F 0 "U12" H 14375 8990 50  0000 C CNN
F 1 "IRFS7730" H 14375 8899 50  0000 C CNN
F 2 "つよつよFET:D2PAK-7PIN" H 14375 8125 50  0001 C CNN
F 3 "" H 14375 8125 50  0001 C CNN
	1    14375 8125
	-1   0    0    -1  
$EndComp
$Comp
L 64PWM-rescue:IRFS7730-FET-Rev.α_Atmega64-rescue U?
U 1 1 65C8DD4F
P 12475 8125
AR Path="/646793A7/65C8DD4F" Ref="U?"  Part="1" 
AR Path="/65C8DD4F" Ref="U?"  Part="1" 
AR Path="/658A5421/65C8DD4F" Ref="U8"  Part="1" 
F 0 "U8" H 12475 8990 50  0000 C CNN
F 1 "IRFS7730" H 12475 8899 50  0000 C CNN
F 2 "つよつよFET:D2PAK-7PIN" H 12475 8125 50  0001 C CNN
F 3 "file:///C:/Users/User/Downloads/A3921-Datasheet.pdf" H 12475 8125 50  0001 C CNN
	1    12475 8125
	1    0    0    -1  
$EndComp
$Comp
L 64PWM-rescue:IRFS7730-FET-Rev.α_Atmega64-rescue U?
U 1 1 65C8DD55
P 14375 9075
AR Path="/646793A7/65C8DD55" Ref="U?"  Part="1" 
AR Path="/65C8DD55" Ref="U?"  Part="1" 
AR Path="/658A5421/65C8DD55" Ref="U13"  Part="1" 
F 0 "U13" H 14375 9940 50  0000 C CNN
F 1 "IRFS7730" H 14375 9849 50  0000 C CNN
F 2 "つよつよFET:D2PAK-7PIN" H 14375 9075 50  0001 C CNN
F 3 "" H 14375 9075 50  0001 C CNN
	1    14375 9075
	-1   0    0    -1  
$EndComp
$Comp
L 64PWM-rescue:IRFS7730-FET-Rev.α_Atmega64-rescue U?
U 1 1 65C8DD5B
P 12475 9075
AR Path="/646793A7/65C8DD5B" Ref="U?"  Part="1" 
AR Path="/65C8DD5B" Ref="U?"  Part="1" 
AR Path="/658A5421/65C8DD5B" Ref="U9"  Part="1" 
F 0 "U9" H 12475 9940 50  0000 C CNN
F 1 "IRFS7730" H 12475 9849 50  0000 C CNN
F 2 "つよつよFET:D2PAK-7PIN" H 12475 9075 50  0001 C CNN
F 3 "" H 12475 9075 50  0001 C CNN
	1    12475 9075
	1    0    0    -1  
$EndComp
Wire Wire Line
	14075 8475 13975 8475
Wire Wire Line
	13975 8475 13975 8575
Wire Wire Line
	14075 8575 13975 8575
Connection ~ 13975 8575
Wire Wire Line
	13975 8575 13975 9100
Wire Wire Line
	14675 8575 14775 8575
Wire Wire Line
	14775 8675 14675 8675
Wire Wire Line
	14775 8775 14675 8775
Wire Wire Line
	14775 9100 13975 9100
Connection ~ 14775 8675
Wire Wire Line
	14775 8675 14775 8775
Connection ~ 14775 8775
Wire Wire Line
	14775 8775 14775 9100
Wire Wire Line
	14075 8675 13875 8675
Wire Wire Line
	13875 7525 14075 7525
Wire Wire Line
	14075 7625 13875 7625
Connection ~ 13875 7625
Wire Wire Line
	13875 7625 13875 7525
Wire Wire Line
	14775 7625 14675 7625
Wire Wire Line
	14775 7725 14675 7725
Wire Wire Line
	14775 7825 14675 7825
Wire Wire Line
	14775 7975 13875 7975
Connection ~ 14775 7725
Wire Wire Line
	14775 7725 14775 7825
Connection ~ 14775 7825
Wire Wire Line
	14775 7825 14775 7975
Connection ~ 13875 7975
Wire Wire Line
	14075 7725 13975 7725
Wire Wire Line
	12875 7725 12775 7725
Wire Wire Line
	12775 7525 12975 7525
Wire Wire Line
	12975 7525 12975 7625
Wire Wire Line
	12975 8675 12775 8675
Wire Wire Line
	12775 8475 12875 8475
Wire Wire Line
	12875 8475 12875 8575
Wire Wire Line
	12875 8575 12775 8575
Wire Wire Line
	12075 8575 12175 8575
Wire Wire Line
	12075 8675 12175 8675
Wire Wire Line
	12075 8775 12175 8775
Connection ~ 12075 8675
Wire Wire Line
	12075 8675 12075 8775
Connection ~ 12075 8775
Wire Wire Line
	12075 8775 12075 9100
Connection ~ 13975 9100
Wire Wire Line
	12025 7625 12175 7625
Wire Wire Line
	12175 7725 12025 7725
Connection ~ 12025 7725
Wire Wire Line
	12175 7825 12025 7825
Connection ~ 12025 7825
Wire Wire Line
	12025 7825 12025 7725
Wire Wire Line
	12975 7625 12775 7625
Connection ~ 12975 7625
Wire Wire Line
	13425 7125 13425 7175
Wire Wire Line
	13425 9150 13425 9100
$Comp
L SMMD_ver.2.0-rescue:+BATT-power #PWR?
U 1 1 65C8DD96
P 13425 7125
AR Path="/646793A7/65C8DD96" Ref="#PWR?"  Part="1" 
AR Path="/65C8DD96" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DD96" Ref="#PWR0108"  Part="1" 
F 0 "#PWR0108" H 13425 6975 50  0001 C CNN
F 1 "+BATT" H 13440 7298 50  0000 C CNN
F 2 "" H 13425 7125 50  0001 C CNN
F 3 "" H 13425 7125 50  0001 C CNN
	1    13425 7125
	-1   0    0    -1  
$EndComp
Wire Wire Line
	11325 7525 11275 7525
Wire Wire Line
	11325 8475 11275 8475
Wire Wire Line
	14775 7625 14775 7725
Wire Wire Line
	12025 7625 12025 7725
Wire Wire Line
	12075 8575 12075 8675
Wire Wire Line
	14775 8575 14775 8675
Wire Wire Line
	13875 7975 13875 8150
Wire Wire Line
	13975 7175 13425 7175
Connection ~ 13425 7175
Wire Wire Line
	13425 7175 12875 7175
Connection ~ 13425 9100
Wire Wire Line
	13675 8150 13875 8150
Wire Wire Line
	13175 8150 12975 8150
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DDA9
P 13425 9150
AR Path="/646793A7/65C8DDA9" Ref="#PWR?"  Part="1" 
AR Path="/65C8DDA9" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DDA9" Ref="#PWR0109"  Part="1" 
F 0 "#PWR0109" H 13425 8950 50  0001 C CNN
F 1 "GNDPWR" H 13429 8996 50  0000 C CNN
F 2 "" H 13425 9100 50  0001 C CNN
F 3 "" H 13425 9100 50  0001 C CNN
	1    13425 9150
	-1   0    0    -1  
$EndComp
Wire Wire Line
	15575 7525 15525 7525
Wire Wire Line
	15575 8475 15525 8475
Connection ~ 14775 7975
Wire Wire Line
	5675 8175 5675 8950
Text GLabel 8225 7375 2    50   Output ~ 0
SB_B
Connection ~ 8125 7375
Wire Wire Line
	8225 7375 8125 7375
Connection ~ 8125 8075
Wire Wire Line
	8125 8075 8225 8075
Text GLabel 8225 8075 2    50   Output ~ 0
SA_B
Wire Wire Line
	8125 7875 8125 8075
Wire Wire Line
	9400 7175 9400 8950
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DDBD
P 4975 7375
AR Path="/646793A7/65C8DDBD" Ref="#PWR?"  Part="1" 
AR Path="/65C8DDBD" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DDBD" Ref="#PWR088"  Part="1" 
F 0 "#PWR088" H 4975 7175 50  0001 C CNN
F 1 "GNDPWR" H 4979 7221 50  0000 C CNN
F 2 "" H 4975 7325 50  0001 C CNN
F 3 "" H 4975 7325 50  0001 C CNN
	1    4975 7375
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DDC3
P 9400 8950
AR Path="/646793A7/65C8DDC3" Ref="#PWR?"  Part="1" 
AR Path="/65C8DDC3" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DDC3" Ref="#PWR0101"  Part="1" 
F 0 "#PWR0101" H 9400 8750 50  0001 C CNN
F 1 "GNDPWR" H 9404 8796 50  0000 C CNN
F 2 "" H 9400 8900 50  0001 C CNN
F 3 "" H 9400 8900 50  0001 C CNN
	1    9400 8950
	-1   0    0    -1  
$EndComp
Wire Wire Line
	9000 8125 9000 7775
Wire Wire Line
	9000 8950 9000 8425
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DDCB
P 9000 8950
AR Path="/646793A7/65C8DDCB" Ref="#PWR?"  Part="1" 
AR Path="/65C8DDCB" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DDCB" Ref="#PWR099"  Part="1" 
F 0 "#PWR099" H 9000 8750 50  0001 C CNN
F 1 "GNDPWR" H 9004 8796 50  0000 C CNN
F 2 "" H 9000 8900 50  0001 C CNN
F 3 "" H 9000 8900 50  0001 C CNN
	1    9000 8950
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DDD1
P 8525 8950
AR Path="/646793A7/65C8DDD1" Ref="#PWR?"  Part="1" 
AR Path="/65C8DDD1" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DDD1" Ref="#PWR097"  Part="1" 
F 0 "#PWR097" H 8525 8750 50  0001 C CNN
F 1 "GNDPWR" H 8529 8796 50  0000 C CNN
F 2 "" H 8525 8900 50  0001 C CNN
F 3 "" H 8525 8900 50  0001 C CNN
	1    8525 8950
	-1   0    0    -1  
$EndComp
Wire Wire Line
	4725 8575 4725 8950
Wire Wire Line
	4725 7875 4725 8275
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DDD9
P 5675 8950
AR Path="/646793A7/65C8DDD9" Ref="#PWR?"  Part="1" 
AR Path="/65C8DDD9" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DDD9" Ref="#PWR089"  Part="1" 
F 0 "#PWR089" H 5675 8750 50  0001 C CNN
F 1 "GNDPWR" H 5679 8796 50  0000 C CNN
F 2 "" H 5675 8900 50  0001 C CNN
F 3 "" H 5675 8900 50  0001 C CNN
	1    5675 8950
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DDDF
P 4725 8950
AR Path="/646793A7/65C8DDDF" Ref="#PWR?"  Part="1" 
AR Path="/65C8DDDF" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DDDF" Ref="#PWR086"  Part="1" 
F 0 "#PWR086" H 4725 8750 50  0001 C CNN
F 1 "GNDPWR" H 4729 8796 50  0000 C CNN
F 2 "" H 4725 8900 50  0001 C CNN
F 3 "" H 4725 8900 50  0001 C CNN
	1    4725 8950
	-1   0    0    -1  
$EndComp
Text GLabel 6075 7975 0    50   Input ~ 0
PHASE_B
Text GLabel 6075 7575 0    50   Input ~ 0
PWM_B
NoConn ~ 7525 8375
Wire Wire Line
	8125 8275 8225 8275
Wire Wire Line
	7825 8275 7725 8275
Wire Wire Line
	7575 8175 7525 8175
Text GLabel 7575 8175 2    50   Output ~ 0
GLA_B
Text GLabel 7575 7975 2    50   Output ~ 0
GHA_B
Text GLabel 7575 7475 2    50   Output ~ 0
GHB_B
Text GLabel 7575 7275 2    50   Output ~ 0
GLB_B
Wire Wire Line
	8125 7575 8125 7375
Wire Wire Line
	7825 7575 7525 7575
Wire Wire Line
	7525 7475 7575 7475
Wire Wire Line
	7575 7275 7525 7275
NoConn ~ 6125 8075
Wire Wire Line
	6125 8175 5675 8175
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DDFB
P 9000 8275
AR Path="/646793A7/65C8DDFB" Ref="C?"  Part="1" 
AR Path="/65C8DDFB" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DDFB" Ref="C41"  Part="1" 
F 0 "C41" H 8900 8375 50  0000 L CNN
F 1 "0.1u" H 8800 8175 50  0000 L CNN
F 2 "Capacitor_SMD:C_0603_1608Metric" H 9038 8125 50  0001 C CNN
F 3 "~" H 9000 8275 50  0001 C CNN
	1    9000 8275
	-1   0    0    -1  
$EndComp
Wire Wire Line
	12075 9100 12875 9100
Wire Wire Line
	12875 8575 12875 9100
Connection ~ 12875 8575
Connection ~ 12875 9100
Wire Wire Line
	5750 8275 5750 8375
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DE06
P 7975 7575
AR Path="/646793A7/65C8DE06" Ref="C?"  Part="1" 
AR Path="/65C8DE06" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DE06" Ref="C36"  Part="1" 
F 0 "C36" V 8000 7350 50  0000 C CNN
F 1 "4.7u 50V" V 7925 7250 50  0000 C CNN
F 2 "Capacitor_SMD:C_1206_3216Metric" H 8013 7425 50  0001 C CNN
F 3 "~" H 7975 7575 50  0001 C CNN
	1    7975 7575
	0    -1   -1   0   
$EndComp
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DE0C
P 7975 7875
AR Path="/646793A7/65C8DE0C" Ref="C?"  Part="1" 
AR Path="/65C8DE0C" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DE0C" Ref="C37"  Part="1" 
F 0 "C37" V 8000 7625 50  0000 C CNN
F 1 "4.7u 50V" V 7925 7525 50  0000 C CNN
F 2 "Capacitor_SMD:C_1206_3216Metric" H 8013 7725 50  0001 C CNN
F 3 "~" H 7975 7875 50  0001 C CNN
	1    7975 7875
	0    -1   -1   0   
$EndComp
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DE12
P 11475 7525
AR Path="/646793A7/65C8DE12" Ref="R?"  Part="1" 
AR Path="/65C8DE12" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DE12" Ref="R32"  Part="1" 
F 0 "R32" V 11675 7475 50  0000 L CNN
F 1 "10" V 11575 7475 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 11405 7525 50  0001 C CNN
F 3 "~" H 11475 7525 50  0001 C CNN
	1    11475 7525
	0    1    -1   0   
$EndComp
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DE18
P 6825 8950
AR Path="/646793A7/65C8DE18" Ref="#PWR?"  Part="1" 
AR Path="/65C8DE18" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DE18" Ref="#PWR091"  Part="1" 
F 0 "#PWR091" H 6825 8750 50  0001 C CNN
F 1 "GNDPWR" H 6829 8796 50  0000 C CNN
F 2 "" H 6825 8900 50  0001 C CNN
F 3 "" H 6825 8900 50  0001 C CNN
	1    6825 8950
	-1   0    0    -1  
$EndComp
Wire Wire Line
	6825 8875 6825 8950
$Comp
L SMMD_ver.2.0-rescue:Motor_DC-Motor M?
U 1 1 65C8DE1F
P 13375 8150
AR Path="/624D0384/65C8DE1F" Ref="M?"  Part="1" 
AR Path="/65C8DE1F" Ref="M?"  Part="1" 
AR Path="/646E8716/65C8DE1F" Ref="M?"  Part="1" 
AR Path="/646793A7/65C8DE1F" Ref="M?"  Part="1" 
AR Path="/658A5421/65C8DE1F" Ref="M2"  Part="1" 
F 0 "M2" V 13175 8075 50  0000 C CNN
F 1 "Motor_L" V 13125 8100 50  0000 C CNN
F 2 "ふっと:AMASS_XT60PW-M" H 13375 8060 50  0001 C CNN
F 3 "~" H 13375 8060 50  0001 C CNN
	1    13375 8150
	0    -1   -1   0   
$EndComp
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DE25
P 4725 8425
AR Path="/646793A7/65C8DE25" Ref="C?"  Part="1" 
AR Path="/65C8DE25" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DE25" Ref="C29"  Part="1" 
F 0 "C29" H 4840 8471 50  0000 L CNN
F 1 "0.1u" H 4840 8380 50  0000 L CNN
F 2 "Capacitor_SMD:C_0603_1608Metric" H 4763 8275 50  0001 C CNN
F 3 "~" H 4725 8425 50  0001 C CNN
	1    4725 8425
	1    0    0    -1  
$EndComp
NoConn ~ 7525 7075
NoConn ~ 6125 7275
NoConn ~ 6125 7375
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DE2E
P 5600 7475
AR Path="/646793A7/65C8DE2E" Ref="R?"  Part="1" 
AR Path="/65C8DE2E" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DE2E" Ref="R29"  Part="1" 
F 0 "R29" V 5650 7275 50  0000 L CNN
F 1 "22k" V 5600 7400 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 5530 7475 50  0001 C CNN
F 3 "~" H 5600 7475 50  0001 C CNN
	1    5600 7475
	0    -1   -1   0   
$EndComp
Text GLabel 7650 8575 0    50   BiDi ~ 0
VBBB
Wire Wire Line
	7650 8575 7725 8575
Connection ~ 7725 8575
Wire Wire Line
	7725 8575 7725 8275
Text GLabel 5375 7475 0    50   BiDi ~ 0
VBBB
Wire Wire Line
	5375 7475 5450 7475
Text Notes 5150 7275 0    50   ~ 0
6us
Text Notes 9000 8475 0    50   ~ 0
Decoupling
Text Notes 7775 8900 0    50   ~ 0
Decoupling
Text Notes 4300 8575 0    50   ~ 0
Decoupling
Text Notes 8900 8475 2    50   ~ 0
Bootstrap
Wire Wire Line
	5750 7475 6125 7475
Connection ~ 4725 7875
Wire Wire Line
	4725 7875 6125 7875
Wire Wire Line
	4725 6950 4725 7075
Connection ~ 4725 7075
Wire Wire Line
	4725 7075 4725 7175
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DE4D
P 5600 7350
AR Path="/646793A7/65C8DE4D" Ref="R?"  Part="1" 
AR Path="/65C8DE4D" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DE4D" Ref="R28"  Part="1" 
F 0 "R28" V 5750 7300 50  0000 L CNN
F 1 "100k" V 5675 7250 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 5530 7350 50  0001 C CNN
F 3 "~" H 5600 7350 50  0001 C CNN
	1    5600 7350
	0    -1   -1   0   
$EndComp
Wire Wire Line
	4975 7375 4975 7350
Wire Wire Line
	4975 7350 5450 7350
Wire Wire Line
	5750 7350 5750 7175
Connection ~ 5750 7175
$Comp
L SMMD_ver.2.0-rescue:+BATT-power #PWR?
U 1 1 65C8DE57
P 8225 8275
AR Path="/646793A7/65C8DE57" Ref="#PWR?"  Part="1" 
AR Path="/65C8DE57" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DE57" Ref="#PWR095"  Part="1" 
F 0 "#PWR095" H 8225 8125 50  0001 C CNN
F 1 "+BATT" V 8275 8275 50  0000 C CNN
F 2 "" H 8225 8275 50  0001 C CNN
F 3 "" H 8225 8275 50  0001 C CNN
	1    8225 8275
	0    1    -1   0   
$EndComp
Wire Wire Line
	6075 7575 6125 7575
Wire Wire Line
	6075 7975 6125 7975
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DE5F
P 11475 8475
AR Path="/646793A7/65C8DE5F" Ref="R?"  Part="1" 
AR Path="/65C8DE5F" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DE5F" Ref="R33"  Part="1" 
F 0 "R33" V 11675 8425 50  0000 L CNN
F 1 "10" V 11575 8425 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 11405 8475 50  0001 C CNN
F 3 "~" H 11475 8475 50  0001 C CNN
	1    11475 8475
	0    1    -1   0   
$EndComp
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DE65
P 15375 7525
AR Path="/646793A7/65C8DE65" Ref="R?"  Part="1" 
AR Path="/65C8DE65" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DE65" Ref="R36"  Part="1" 
F 0 "R36" V 15575 7475 50  0000 L CNN
F 1 "10" V 15475 7475 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 15305 7525 50  0001 C CNN
F 3 "~" H 15375 7525 50  0001 C CNN
	1    15375 7525
	0    1    -1   0   
$EndComp
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DE6B
P 15375 8475
AR Path="/646793A7/65C8DE6B" Ref="R?"  Part="1" 
AR Path="/65C8DE6B" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DE6B" Ref="R37"  Part="1" 
F 0 "R37" V 15575 8425 50  0000 L CNN
F 1 "10" V 15475 8425 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 15305 8475 50  0001 C CNN
F 3 "~" H 15375 8475 50  0001 C CNN
	1    15375 8475
	0    1    -1   0   
$EndComp
Wire Wire Line
	5750 7175 5300 7175
Wire Wire Line
	4725 7075 6125 7075
Wire Wire Line
	4725 7775 6125 7775
Connection ~ 4725 7775
Wire Wire Line
	4725 7775 4725 7875
Wire Wire Line
	4725 7675 6125 7675
Connection ~ 4725 7675
Wire Wire Line
	4725 7675 4725 7775
Wire Wire Line
	4725 7175 5100 7175
Connection ~ 4725 7175
Wire Wire Line
	4725 7175 4725 7675
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DE8D
P 5900 8375
AR Path="/646793A7/65C8DE8D" Ref="C?"  Part="1" 
AR Path="/65C8DE8D" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DE8D" Ref="C31"  Part="1" 
F 0 "C31" V 6025 8375 50  0000 C CNN
F 1 "4.7u50V" V 6100 8375 50  0000 C CNN
F 2 "Capacitor_SMD:C_1206_3216Metric" H 5938 8225 50  0001 C CNN
F 3 "~" H 5900 8375 50  0001 C CNN
	1    5900 8375
	0    1    1    0   
$EndComp
Wire Wire Line
	5750 8275 6125 8275
Wire Wire Line
	6050 8375 6125 8375
NoConn ~ 3150 8900
Wire Wire Line
	1650 7950 1650 8100
Wire Wire Line
	1250 8100 1650 8100
Connection ~ 1650 8100
Wire Wire Line
	1650 8100 1650 8300
Wire Wire Line
	1250 9000 1650 9000
Wire Wire Line
	1250 8400 1650 8400
Connection ~ 1250 8400
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DEAB
P 3625 8250
AR Path="/646793A7/65C8DEAB" Ref="C?"  Part="1" 
AR Path="/65C8DEAB" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DEAB" Ref="C27"  Part="1" 
F 0 "C27" H 3800 8225 50  0000 L CNN
F 1 "0.1u " H 3700 8150 50  0000 L CNN
F 2 "Capacitor_SMD:C_0603_1608Metric" H 3663 8100 50  0001 C CNN
F 3 "~" H 3625 8250 50  0001 C CNN
	1    3625 8250
	-1   0    0    -1  
$EndComp
Connection ~ 3625 8400
Text GLabel 1100 8700 0    50   Input ~ 0
PWM_A1
Text GLabel 1100 8500 0    50   Input ~ 0
PWM_B1
Text GLabel 1100 8600 0    50   Input ~ 0
PHASE_B1
Text GLabel 1100 8800 0    50   Input ~ 0
PHASE_A1
Wire Wire Line
	1100 8500 1650 8500
Wire Wire Line
	1100 8600 1650 8600
Wire Wire Line
	1100 8700 1650 8700
Wire Wire Line
	1100 8800 1650 8800
$Comp
L SMMD_ver.2.0-rescue:Conn_01x06-Connector_Generic J?
U 1 1 65C8DEBE
P 950 7125
AR Path="/64412611/65C8DEBE" Ref="J?"  Part="1" 
AR Path="/65C8DEBE" Ref="J?"  Part="1" 
AR Path="/6480929E/646ACC14/65C8DEBE" Ref="J?"  Part="1" 
AR Path="/6480929E/65C8DEBE" Ref="J?"  Part="1" 
AR Path="/658A5421/65C8DEBE" Ref="J23"  Part="1" 
F 0 "J23" H 1150 6975 50  0000 C CNN
F 1 "PWMOUT" H 1225 6900 50  0000 C CNN
F 2 "Connector_PinSocket_2.54mm:PinSocket_1x06_P2.54mm_Vertical" H 950 7125 50  0001 C CNN
F 3 "~" H 950 7125 50  0001 C CNN
	1    950  7125
	-1   0    0    -1  
$EndComp
Wire Wire Line
	1150 6925 1150 6900
$Comp
L SMMD_ver.2.0-rescue:+5V-power #PWR?
U 1 1 65C8DEC5
P 1150 6900
AR Path="/62C2CE4F/65C8DEC5" Ref="#PWR?"  Part="1" 
AR Path="/65C8DEC5" Ref="#PWR?"  Part="1" 
AR Path="/624D0384/65C8DEC5" Ref="#PWR?"  Part="1" 
AR Path="/64412611/65C8DEC5" Ref="#PWR?"  Part="1" 
AR Path="/6480929E/646ACC14/65C8DEC5" Ref="#PWR?"  Part="1" 
AR Path="/6480929E/65C8DEC5" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DEC5" Ref="#PWR070"  Part="1" 
F 0 "#PWR070" H 1150 6750 50  0001 C CNN
F 1 "+5V" H 1165 7073 50  0000 C CNN
F 2 "" H 1150 6900 50  0001 C CNN
F 3 "" H 1150 6900 50  0001 C CNN
	1    1150 6900
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:GND-power #PWR?
U 1 1 65C8DECB
P 1150 7475
AR Path="/62C2CE4F/65C8DECB" Ref="#PWR?"  Part="1" 
AR Path="/65C8DECB" Ref="#PWR?"  Part="1" 
AR Path="/624D0384/65C8DECB" Ref="#PWR?"  Part="1" 
AR Path="/64412611/65C8DECB" Ref="#PWR?"  Part="1" 
AR Path="/6480929E/646ACC14/65C8DECB" Ref="#PWR?"  Part="1" 
AR Path="/6480929E/65C8DECB" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DECB" Ref="#PWR071"  Part="1" 
F 0 "#PWR071" H 1150 7225 50  0001 C CNN
F 1 "GND" H 1155 7302 50  0000 C CNN
F 2 "" H 1150 7475 50  0001 C CNN
F 3 "" H 1150 7475 50  0001 C CNN
	1    1150 7475
	-1   0    0    -1  
$EndComp
Wire Wire Line
	1150 7425 1150 7475
Wire Wire Line
	1150 7025 1200 7025
Wire Wire Line
	1150 7125 1200 7125
Wire Wire Line
	1150 7225 1200 7225
Wire Wire Line
	1150 7325 1200 7325
Text GLabel 1200 7025 2    50   Output ~ 0
PWM_B1
Text GLabel 1200 7225 2    50   Output ~ 0
PWM_A1
Text GLabel 1200 7325 2    50   Output ~ 0
PHASE_A1
Text GLabel 1200 7125 2    50   Output ~ 0
PHASE_B1
Wire Wire Line
	13425 9100 13975 9100
Wire Wire Line
	12875 9100 13425 9100
Wire Wire Line
	12875 7175 12875 7725
Wire Wire Line
	13975 7175 13975 7725
Wire Wire Line
	13875 7625 13875 7975
$Comp
L SMMD_ver.2.0-rescue:D-Device D?
U 1 1 65C8DEF1
P 7975 8275
AR Path="/646793A7/65C8DEF1" Ref="D?"  Part="1" 
AR Path="/65C8DEF1" Ref="D?"  Part="1" 
AR Path="/658A5421/65C8DEF1" Ref="D12"  Part="1" 
F 0 "D12" H 7975 8175 50  0000 C CNN
F 1 "SS204FL" H 7975 8100 50  0000 C CNN
F 2 "Diode_SMD:D_MELF" H 7975 8275 50  0001 C CNN
F 3 "~" H 7975 8275 50  0001 C CNN
	1    7975 8275
	1    0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:+5V-power #PWR?
U 1 1 65C8DEFD
P 2975 4100
AR Path="/646793A7/65C8DEFD" Ref="#PWR?"  Part="1" 
AR Path="/65C8DEFD" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DEFD" Ref="#PWR082"  Part="1" 
F 0 "#PWR082" H 2975 3950 50  0001 C CNN
F 1 "+5V" H 2990 4273 50  0000 C CNN
F 2 "" H 2975 4100 50  0001 C CNN
F 3 "" H 2975 4100 50  0001 C CNN
	1    2975 4100
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DF16
P 2125 5050
AR Path="/65C8DF16" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DF16" Ref="R25"  Part="1" 
F 0 "R25" H 2195 5096 50  0000 L CNN
F 1 "R" H 2195 5005 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 2055 5050 50  0001 C CNN
F 3 "~" H 2125 5050 50  0001 C CNN
	1    2125 5050
	1    0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:LED-Device D?
U 1 1 65C8DF1C
P 2125 5450
AR Path="/65C8DF1C" Ref="D?"  Part="1" 
AR Path="/658A5421/65C8DF1C" Ref="D10"  Part="1" 
F 0 "D10" V 2164 5332 50  0000 R CNN
F 1 "LED" V 2073 5332 50  0000 R CNN
F 2 "LED_SMD:LED_0603_1608Metric_Pad1.05x0.95mm_HandSolder" H 2125 5450 50  0001 C CNN
F 3 "~" H 2125 5450 50  0001 C CNN
	1    2125 5450
	0    -1   -1   0   
$EndComp
Wire Wire Line
	2125 5600 2125 5700
Wire Wire Line
	2125 5300 2125 5200
$Comp
L SMMD_ver.2.0-rescue:GND-power #PWR?
U 1 1 65C8DF24
P 2650 5375
AR Path="/62C2CE4F/65C8DF24" Ref="#PWR?"  Part="1" 
AR Path="/65C8DF24" Ref="#PWR?"  Part="1" 
AR Path="/624D0384/65C8DF24" Ref="#PWR?"  Part="1" 
AR Path="/646E8716/65C8DF24" Ref="#PWR?"  Part="1" 
AR Path="/646793A7/65C8DF24" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DF24" Ref="#PWR081"  Part="1" 
F 0 "#PWR081" H 2650 5125 50  0001 C CNN
F 1 "GND" H 2655 5202 50  0000 C CNN
F 2 "" H 2650 5375 50  0001 C CNN
F 3 "" H 2650 5375 50  0001 C CNN
	1    2650 5375
	1    0    0    -1  
$EndComp
Text Notes 10450 8250 0    50   ~ 0
Snubber_C
$Comp
L SMMD_ver.2.0-rescue:Conn_01x02-Connector_Generic J?
U 1 1 65C8DF33
P 3000 3275
AR Path="/65C8DF33" Ref="J?"  Part="1" 
AR Path="/658A5421/65C8DF33" Ref="J25"  Part="1" 
F 0 "J25" H 3080 3267 50  0000 L CNN
F 1 "FAN" H 3080 3176 50  0000 L CNN
F 2 "Connector_JST:JST_GH_BM02B-GHS-TBT_1x02-1MP_P1.25mm_Vertical" H 3000 3275 50  0001 C CNN
F 3 "~" H 3000 3275 50  0001 C CNN
	1    3000 3275
	1    0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:+BATT-power #PWR?
U 1 1 65C8DF39
P 1425 2325
AR Path="/646E8716/65C8DF39" Ref="#PWR?"  Part="1" 
AR Path="/65C8DF39" Ref="#PWR?"  Part="1" 
AR Path="/646793A7/65C8DF39" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DF39" Ref="#PWR073"  Part="1" 
F 0 "#PWR073" H 1425 2175 50  0001 C CNN
F 1 "+BATT" H 1440 2498 50  0000 C CNN
F 2 "" H 1425 2325 50  0001 C CNN
F 3 "" H 1425 2325 50  0001 C CNN
	1    1425 2325
	1    0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:+BATT-power #PWR?
U 1 1 65C8DF3F
P 2650 2525
AR Path="/646E8716/65C8DF3F" Ref="#PWR?"  Part="1" 
AR Path="/65C8DF3F" Ref="#PWR?"  Part="1" 
AR Path="/646793A7/65C8DF3F" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DF3F" Ref="#PWR080"  Part="1" 
F 0 "#PWR080" H 2650 2375 50  0001 C CNN
F 1 "+BATT" H 2665 2698 50  0000 C CNN
F 2 "" H 2650 2525 50  0001 C CNN
F 3 "" H 2650 2525 50  0001 C CNN
	1    2650 2525
	1    0    0    -1  
$EndComp
Wire Wire Line
	2650 2525 2650 2575
Wire Wire Line
	2650 2575 3100 2575
Wire Wire Line
	3100 2575 3100 2525
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DF48
P 2150 2775
AR Path="/646E8716/65C8DF48" Ref="#PWR?"  Part="1" 
AR Path="/65C8DF48" Ref="#PWR?"  Part="1" 
AR Path="/646793A7/65C8DF48" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DF48" Ref="#PWR077"  Part="1" 
F 0 "#PWR077" H 2150 2575 50  0001 C CNN
F 1 "GNDPWR" H 2154 2621 50  0000 C CNN
F 2 "" H 2150 2725 50  0001 C CNN
F 3 "" H 2150 2725 50  0001 C CNN
	1    2150 2775
	1    0    0    -1  
$EndComp
Wire Wire Line
	2150 2525 2150 2775
Wire Wire Line
	2600 3275 2800 3275
Wire Wire Line
	2600 3375 2800 3375
Wire Wire Line
	1425 2650 1425 3100
Wire Wire Line
	1425 2325 1425 2550
Text Notes 11525 7450 0    50   ~ 0
47
Wire Wire Line
	11625 8475 12175 8475
Wire Wire Line
	11625 7525 12175 7525
Wire Wire Line
	14675 7525 15225 7525
Wire Wire Line
	14775 7975 15625 7975
Wire Wire Line
	14675 8475 15225 8475
Connection ~ 12975 8150
Wire Wire Line
	12975 7625 12975 8150
Connection ~ 13875 8150
Wire Wire Line
	12975 8150 12975 8675
Wire Wire Line
	13875 8150 13875 8675
Wire Wire Line
	11275 8150 12025 8150
Wire Wire Line
	12025 7825 12025 8150
Connection ~ 12025 8150
Wire Wire Line
	12025 8150 12975 8150
$Comp
L SMMD_ver.2.0-rescue:+BATT-power #PWR?
U 1 1 65C8DF64
P 10225 7025
AR Path="/646793A7/65C8DF64" Ref="#PWR?"  Part="1" 
AR Path="/65C8DF64" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DF64" Ref="#PWR0104"  Part="1" 
F 0 "#PWR0104" H 10225 6875 50  0001 C CNN
F 1 "+BATT" H 10240 7198 50  0000 C CNN
F 2 "" H 10225 7025 50  0001 C CNN
F 3 "" H 10225 7025 50  0001 C CNN
	1    10225 7025
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DF6A
P 10225 8925
AR Path="/646793A7/65C8DF6A" Ref="#PWR?"  Part="1" 
AR Path="/65C8DF6A" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DF6A" Ref="#PWR0105"  Part="1" 
F 0 "#PWR0105" H 10225 8725 50  0001 C CNN
F 1 "GNDPWR" H 10229 8771 50  0000 C CNN
F 2 "" H 10225 8875 50  0001 C CNN
F 3 "" H 10225 8875 50  0001 C CNN
	1    10225 8925
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:CP-Device C?
U 1 1 65C8DF7B
P 10225 8025
AR Path="/65C8DF7B" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DF7B" Ref="C43"  Part="1" 
F 0 "C43" H 10343 8071 50  0000 L CNN
F 1 "100uF" H 10343 7980 50  0000 L CNN
F 2 "Capacitor_THT:CP_Radial_D8.0mm_P5.00mm" H 10263 7875 50  0001 C CNN
F 3 "~" H 10225 8025 50  0001 C CNN
	1    10225 8025
	1    0    0    -1  
$EndComp
Wire Wire Line
	8525 8125 8525 7775
Connection ~ 8525 7775
Wire Wire Line
	8525 7775 9000 7775
Wire Wire Line
	8525 8425 8525 8950
Text Notes 5775 7375 0    50   ~ 0
20k??
Text Notes 5075 7425 0    50   ~ 0
2.3us
Wire Wire Line
	7525 8075 8125 8075
Wire Wire Line
	8125 7375 7525 7375
Wire Wire Line
	7525 7175 9400 7175
Connection ~ 6125 7175
Wire Wire Line
	6125 7175 6250 7175
Wire Wire Line
	5750 7175 6125 7175
$Comp
L 64PWM-rescue:A3921-A3921 IC?
U 1 1 65C8DE9B
P 7525 7075
AR Path="/646793A7/65C8DE9B" Ref="IC?"  Part="1" 
AR Path="/65C8DE9B" Ref="IC?"  Part="1" 
AR Path="/658A5421/65C8DE9B" Ref="IC2"  Part="1" 
F 0 "IC2" H 8225 7340 50  0000 C CNN
F 1 "A3921" H 8225 7249 50  0000 C CNN
F 2 "ふっと:A3921" H 8775 7175 50  0001 L CNN
F 3 "http://www.allegromicro.com/~/media/Files/Datasheets/A3921-Datasheet.ashx?la=en&hash=97529A83BF6543E7B2E0B23F3CD9C54723611927" H 8775 7075 50  0001 L CNN
F 4 "Automotive Full Bridge MOSFET Driver" H 8775 6975 50  0001 L CNN "Description"
F 5 "1.2" H 8775 6875 50  0001 L CNN "Height"
F 6 "Allegro Microsystems" H 8775 6775 50  0001 L CNN "Manufacturer_Name"
F 7 "A3921" H 8775 6675 50  0001 L CNN "Manufacturer_Part_Number"
F 8 "" H 8775 6575 50  0001 L CNN "Arrow Part Number"
F 9 "" H 8775 6475 50  0001 L CNN "Arrow Price/Stock"
F 10 "" H 8775 6375 50  0001 L CNN "Mouser Part Number"
F 11 "" H 8775 6275 50  0001 L CNN "Mouser Price/Stock"
	1    7525 7075
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:URB4805S-6WR3-DCDC U4
U 1 1 65965EC2
P 1375 4700
F 0 "U4" V 1900 4875 50  0000 L CNN
F 1 "URB4805S-6WR3" V 2000 4600 50  0000 L CNN
F 2 "Connector_PinHeader_2.54mm:PinHeader_1x08_P2.54mm_Vertical" H 1375 4700 50  0001 C CNN
F 3 "" H 1375 4700 50  0001 C CNN
	1    1375 4700
	0    1    1    0   
$EndComp
Wire Wire Line
	1925 4500 2125 4500
Wire Wire Line
	2500 4500 2500 3950
Connection ~ 2125 4500
Wire Wire Line
	2125 4500 2500 4500
Wire Wire Line
	1925 4200 2125 4200
Connection ~ 2125 4200
Wire Wire Line
	2125 4200 2650 4200
Wire Wire Line
	2650 4200 2650 5200
Wire Wire Line
	1925 4400 1925 4200
NoConn ~ 1925 4600
NoConn ~ 1925 4800
NoConn ~ 1925 5000
NoConn ~ 1925 5100
Wire Wire Line
	2975 4100 2975 4900
Wire Wire Line
	1825 4200 1925 4200
Connection ~ 1925 4200
Wire Wire Line
	1925 4900 2125 4900
Connection ~ 2125 4900
Wire Wire Line
	2125 4900 2975 4900
$Comp
L SMMD_ver.2.0-rescue:CP-Device C?
U 1 1 65F4F85D
P 2975 5050
AR Path="/646E8716/65F4F85D" Ref="C?"  Part="1" 
AR Path="/65F4F85D" Ref="C?"  Part="1" 
AR Path="/646793A7/65F4F85D" Ref="C?"  Part="1" 
AR Path="/658A5421/65F4F85D" Ref="C26"  Part="1" 
F 0 "C26" H 2675 5100 50  0000 L CNN
F 1 "22u" H 2675 5025 50  0000 L CNN
F 2 "Capacitor_THT:CP_Radial_D8.0mm_P5.00mm" H 3013 4900 50  0001 C CNN
F 3 "~" H 2975 5050 50  0001 C CNN
	1    2975 5050
	1    0    0    -1  
$EndComp
Connection ~ 2975 4900
Wire Wire Line
	2975 5200 2650 5200
Connection ~ 2650 5200
Wire Wire Line
	2650 5200 2650 5375
Wire Notes Line
	6650 3150 6650 3775
Wire Notes Line
	6650 3775 6625 3775
Text Notes 4275 3175 0    50   ~ 0
These sensitive components should\nnever be connected directly to the supply common or to a\ncommon ground plane. They must be referenced directly to the\nGND pin.
Wire Notes Line
	6225 3150 6650 3150
Wire Notes Line
	6225 3150 6225 3125
Wire Notes Line
	6500 3600 6500 3150
Wire Wire Line
	9275 3775 9275 5550
$Comp
L SMMD_ver.2.0-rescue:CP-Device C?
U 1 1 65C8DFC4
P 10225 4675
AR Path="/65C8DFC4" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DFC4" Ref="C42"  Part="1" 
F 0 "C42" H 10343 4721 50  0000 L CNN
F 1 "100uF" H 10343 4630 50  0000 L CNN
F 2 "Capacitor_THT:CP_Radial_D8.0mm_P5.00mm" H 10263 4525 50  0001 C CNN
F 3 "~" H 10225 4675 50  0001 C CNN
	1    10225 4675
	1    0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DFB3
P 10225 5575
AR Path="/646793A7/65C8DFB3" Ref="#PWR?"  Part="1" 
AR Path="/65C8DFB3" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DFB3" Ref="#PWR0103"  Part="1" 
F 0 "#PWR0103" H 10225 5375 50  0001 C CNN
F 1 "GNDPWR" H 10229 5421 50  0000 C CNN
F 2 "" H 10225 5525 50  0001 C CNN
F 3 "" H 10225 5525 50  0001 C CNN
	1    10225 5575
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:+BATT-power #PWR?
U 1 1 65C8DFAD
P 10225 3675
AR Path="/646793A7/65C8DFAD" Ref="#PWR?"  Part="1" 
AR Path="/65C8DFAD" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DFAD" Ref="#PWR0102"  Part="1" 
F 0 "#PWR0102" H 10225 3525 50  0001 C CNN
F 1 "+BATT" H 10240 3848 50  0000 C CNN
F 2 "" H 10225 3675 50  0001 C CNN
F 3 "" H 10225 3675 50  0001 C CNN
	1    10225 3675
	-1   0    0    -1  
$EndComp
Text Notes 10450 4900 0    50   ~ 0
Snubber_C
Text Notes 5000 5625 0    50   ~ 0
Use when less than 4 cells.
Text Notes 5000 5525 0    50   ~ 0
This capacitor must have a minimum\nvalue of 220 nF, and is typically 470 nF.
Wire Notes Line
	5525 4975 5525 5350
Wire Notes Line
	5700 4975 5525 4975
Wire Notes Line
	8775 3450 8775 4525
Wire Notes Line
	8775 4525 8500 4525
Text Notes 8925 3475 0    50   ~ 0
Depends on Qg of FET
Wire Notes Line
	8775 3450 8875 3450
Wire Notes Line
	8525 4225 8775 4225
Text Notes 9075 6025 0    50   ~ 0
Diode
Wire Notes Line
	8250 5050 8250 5900
Wire Notes Line
	8150 5050 8250 5050
Text Notes 8275 5950 0    50   ~ 0
Reverse current protection
Wire Wire Line
	4725 4775 6125 4775
Connection ~ 4725 4775
Text Notes 5750 3975 0    50   ~ 0
20k??
Wire Wire Line
	8525 5025 8525 5550
Text Notes 8250 5000 0    50   ~ 0
4.7u??
Text Notes 8300 5175 0    50   ~ 0
CREG
Text Notes 8150 4325 0    50   ~ 0
CBOOTB
Text Notes 8150 4625 0    50   ~ 0
CBOOTA
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DEE8
P 8525 4875
AR Path="/646793A7/65C8DEE8" Ref="C?"  Part="1" 
AR Path="/65C8DEE8" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DEE8" Ref="C38"  Part="1" 
F 0 "C38" H 8425 4975 50  0000 L CNN
F 1 "22u" H 8325 4775 50  0000 L CNN
F 2 "Capacitor_SMD:C_0603_1608Metric" H 8563 4725 50  0001 C CNN
F 3 "~" H 8525 4875 50  0001 C CNN
	1    8525 4875
	-1   0    0    -1  
$EndComp
Text Notes 5150 4025 0    50   ~ 0
2.3us
Wire Wire Line
	12875 5525 13425 5525
Wire Wire Line
	12975 4225 12975 4575
Wire Wire Line
	12875 3775 12875 4325
Wire Wire Line
	13875 4225 13875 4575
Wire Wire Line
	13975 3775 13975 4325
Wire Wire Line
	12975 4775 12975 5275
Wire Wire Line
	13425 5525 13975 5525
Wire Wire Line
	13875 4775 13875 5275
Wire Wire Line
	5750 3775 6125 3775
Wire Wire Line
	6050 4975 6125 4975
Wire Wire Line
	5750 4875 6125 4875
$Comp
L 64PWM-rescue:A3921-A3921 IC?
U 1 1 65C8DE85
P 7525 3675
AR Path="/646793A7/65C8DE85" Ref="IC?"  Part="1" 
AR Path="/65C8DE85" Ref="IC?"  Part="1" 
AR Path="/658A5421/65C8DE85" Ref="IC1"  Part="1" 
F 0 "IC1" H 8225 3940 50  0000 C CNN
F 1 "A3921" H 8225 3849 50  0000 C CNN
F 2 "ふっと:A3921" H 8775 3775 50  0001 L CNN
F 3 "http://www.allegromicro.com/~/media/Files/Datasheets/A3921-Datasheet.ashx?la=en&hash=97529A83BF6543E7B2E0B23F3CD9C54723611927" H 8775 3675 50  0001 L CNN
F 4 "Automotive Full Bridge MOSFET Driver" H 8775 3575 50  0001 L CNN "Description"
F 5 "1.2" H 8775 3475 50  0001 L CNN "Height"
F 6 "Allegro Microsystems" H 8775 3375 50  0001 L CNN "Manufacturer_Name"
F 7 "A3921" H 8775 3275 50  0001 L CNN "Manufacturer_Part_Number"
F 8 "" H 8775 3175 50  0001 L CNN "Arrow Part Number"
F 9 "" H 8775 3075 50  0001 L CNN "Arrow Price/Stock"
F 10 "" H 8775 2975 50  0001 L CNN "Mouser Part Number"
F 11 "" H 8775 2875 50  0001 L CNN "Mouser Price/Stock"
	1    7525 3675
	-1   0    0    -1  
$EndComp
Wire Wire Line
	4725 3775 4725 4275
Connection ~ 4725 3775
Wire Wire Line
	4725 3775 5100 3775
Wire Wire Line
	4725 4275 4725 4375
Connection ~ 4725 4275
Wire Wire Line
	4725 4275 6125 4275
Wire Wire Line
	4725 4375 4725 4475
Connection ~ 4725 4375
Wire Wire Line
	4725 4375 6125 4375
Wire Wire Line
	4725 3675 6125 3675
Wire Wire Line
	5750 3775 5300 3775
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DCFA
P 15375 5075
AR Path="/646793A7/65C8DCFA" Ref="R?"  Part="1" 
AR Path="/65C8DCFA" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DCFA" Ref="R35"  Part="1" 
F 0 "R35" V 15575 5025 50  0000 L CNN
F 1 "10" V 15475 5025 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 15305 5075 50  0001 C CNN
F 3 "~" H 15375 5075 50  0001 C CNN
	1    15375 5075
	0    1    -1   0   
$EndComp
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DCF4
P 15375 4125
AR Path="/646793A7/65C8DCF4" Ref="R?"  Part="1" 
AR Path="/65C8DCF4" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DCF4" Ref="R34"  Part="1" 
F 0 "R34" V 15575 4075 50  0000 L CNN
F 1 "10" V 15475 4075 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 15305 4125 50  0001 C CNN
F 3 "~" H 15375 4125 50  0001 C CNN
	1    15375 4125
	0    1    -1   0   
$EndComp
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DCEE
P 11475 5075
AR Path="/646793A7/65C8DCEE" Ref="R?"  Part="1" 
AR Path="/65C8DCEE" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DCEE" Ref="R31"  Part="1" 
F 0 "R31" V 11675 5025 50  0000 L CNN
F 1 "10" V 11575 5025 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 11405 5075 50  0001 C CNN
F 3 "~" H 11475 5075 50  0001 C CNN
	1    11475 5075
	0    1    -1   0   
$EndComp
Wire Wire Line
	6075 4575 6125 4575
Wire Wire Line
	6075 4175 6125 4175
$Comp
L SMMD_ver.2.0-rescue:+BATT-power #PWR?
U 1 1 65C8DCE6
P 8225 4875
AR Path="/646793A7/65C8DCE6" Ref="#PWR?"  Part="1" 
AR Path="/65C8DCE6" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DCE6" Ref="#PWR094"  Part="1" 
F 0 "#PWR094" H 8225 4725 50  0001 C CNN
F 1 "+BATT" V 8275 4875 50  0000 C CNN
F 2 "" H 8225 4875 50  0001 C CNN
F 3 "" H 8225 4875 50  0001 C CNN
	1    8225 4875
	0    1    -1   0   
$EndComp
Connection ~ 5750 3775
Wire Wire Line
	5750 3950 5750 3775
Wire Wire Line
	4975 3950 5450 3950
Wire Wire Line
	4975 3975 4975 3950
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DCDB
P 5600 3950
AR Path="/646793A7/65C8DCDB" Ref="R?"  Part="1" 
AR Path="/65C8DCDB" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DCDB" Ref="R26"  Part="1" 
F 0 "R26" V 5750 3900 50  0000 L CNN
F 1 "100k" V 5675 3850 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 5530 3950 50  0001 C CNN
F 3 "~" H 5600 3950 50  0001 C CNN
	1    5600 3950
	0    -1   -1   0   
$EndComp
Wire Wire Line
	4725 3675 4725 3775
Connection ~ 4725 3675
Wire Wire Line
	4725 3550 4725 3675
Wire Wire Line
	4725 4475 6125 4475
Connection ~ 4725 4475
Wire Wire Line
	5750 4075 6125 4075
Text Notes 8675 5100 2    50   ~ 0
Bootstrap
Text Notes 4300 5175 0    50   ~ 0
Decoupling
Text Notes 7775 5500 0    50   ~ 0
Decoupling
Text Notes 8700 5100 0    50   ~ 0
Decoupling
Text Notes 5150 3875 0    50   ~ 0
6us
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DCCA
P 5900 4975
AR Path="/646793A7/65C8DCCA" Ref="C?"  Part="1" 
AR Path="/65C8DCCA" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DCCA" Ref="C30"  Part="1" 
F 0 "C30" V 6025 4975 50  0000 C CNN
F 1 "4.7u 50V" V 6100 4975 50  0000 C CNN
F 2 "Capacitor_SMD:C_1206_3216Metric" H 5938 4825 50  0001 C CNN
F 3 "~" H 5900 4975 50  0001 C CNN
	1    5900 4975
	0    1    1    0   
$EndComp
Wire Wire Line
	5375 4075 5450 4075
Text GLabel 5375 4075 0    50   BiDi ~ 0
VBBA
Wire Wire Line
	7725 5175 7725 4875
Connection ~ 7725 5175
Wire Wire Line
	7650 5175 7725 5175
Text GLabel 7650 5175 0    50   BiDi ~ 0
VBBA
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DCBE
P 5600 4075
AR Path="/646793A7/65C8DCBE" Ref="R?"  Part="1" 
AR Path="/65C8DCBE" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DCBE" Ref="R27"  Part="1" 
F 0 "R27" V 5500 4000 50  0000 L CNN
F 1 "22k" V 5600 4000 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 5530 4075 50  0001 C CNN
F 3 "~" H 5600 4075 50  0001 C CNN
	1    5600 4075
	0    -1   -1   0   
$EndComp
NoConn ~ 6125 3975
NoConn ~ 6125 3875
NoConn ~ 7525 3675
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DCB5
P 4725 4625
AR Path="/646793A7/65C8DCB5" Ref="C?"  Part="1" 
AR Path="/65C8DCB5" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DCB5" Ref="C28"  Part="1" 
F 0 "C28" H 4840 4671 50  0000 L CNN
F 1 "0.1u" H 4840 4580 50  0000 L CNN
F 2 "Capacitor_SMD:C_0603_1608Metric" H 4763 4475 50  0001 C CNN
F 3 "~" H 4725 4625 50  0001 C CNN
	1    4725 4625
	1    0    0    -1  
$EndComp
Text Notes 12125 6225 0    197  ~ 39
Bridge_A
$Comp
L SMMD_ver.2.0-rescue:Motor_DC-Motor M?
U 1 1 65C8DCA4
P 13375 4775
AR Path="/624D0384/65C8DCA4" Ref="M?"  Part="1" 
AR Path="/65C8DCA4" Ref="M?"  Part="1" 
AR Path="/646E8716/65C8DCA4" Ref="M?"  Part="1" 
AR Path="/646793A7/65C8DCA4" Ref="M?"  Part="1" 
AR Path="/658A5421/65C8DCA4" Ref="M1"  Part="1" 
F 0 "M1" V 13175 4700 50  0000 C CNN
F 1 "Motor_L" V 13125 4725 50  0000 C CNN
F 2 "ふっと:AMASS_XT60PW-M" H 13375 4685 50  0001 C CNN
F 3 "~" H 13375 4685 50  0001 C CNN
	1    13375 4775
	0    -1   -1   0   
$EndComp
Text Notes 5800 6250 0    197  ~ 39
Gate_driver_A
Wire Wire Line
	6825 5475 6825 5550
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DC9C
P 6825 5550
AR Path="/646793A7/65C8DC9C" Ref="#PWR?"  Part="1" 
AR Path="/65C8DC9C" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DC9C" Ref="#PWR090"  Part="1" 
F 0 "#PWR090" H 6825 5350 50  0001 C CNN
F 1 "GNDPWR" H 6829 5396 50  0000 C CNN
F 2 "" H 6825 5500 50  0001 C CNN
F 3 "" H 6825 5500 50  0001 C CNN
	1    6825 5550
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:R-Device R?
U 1 1 65C8DC92
P 11475 4125
AR Path="/646793A7/65C8DC92" Ref="R?"  Part="1" 
AR Path="/65C8DC92" Ref="R?"  Part="1" 
AR Path="/658A5421/65C8DC92" Ref="R30"  Part="1" 
F 0 "R30" V 11675 4075 50  0000 L CNN
F 1 "10" V 11575 4075 50  0000 L CNN
F 2 "Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder" V 11405 4125 50  0001 C CNN
F 3 "~" H 11475 4125 50  0001 C CNN
	1    11475 4125
	0    1    -1   0   
$EndComp
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DC5F
P 7975 4475
AR Path="/646793A7/65C8DC5F" Ref="C?"  Part="1" 
AR Path="/65C8DC5F" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DC5F" Ref="C35"  Part="1" 
F 0 "C35" V 8000 4225 50  0000 C CNN
F 1 "4.7u 50V" V 7925 4125 50  0000 C CNN
F 2 "Capacitor_SMD:C_1206_3216Metric" H 8013 4325 50  0001 C CNN
F 3 "~" H 7975 4475 50  0001 C CNN
	1    7975 4475
	0    -1   -1   0   
$EndComp
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DC59
P 7975 4175
AR Path="/646793A7/65C8DC59" Ref="C?"  Part="1" 
AR Path="/65C8DC59" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DC59" Ref="C34"  Part="1" 
F 0 "C34" V 8000 3925 50  0000 C CNN
F 1 "4.7u 50V" V 7925 3825 50  0000 C CNN
F 2 "Capacitor_SMD:C_1206_3216Metric" H 8013 4025 50  0001 C CNN
F 3 "~" H 7975 4175 50  0001 C CNN
	1    7975 4175
	0    -1   -1   0   
$EndComp
Wire Wire Line
	5750 4875 5750 4975
Connection ~ 12875 5525
Connection ~ 12875 5175
Wire Wire Line
	12875 5175 12875 5525
Wire Wire Line
	12075 5525 12875 5525
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DC1F
P 8875 4875
AR Path="/646793A7/65C8DC1F" Ref="C?"  Part="1" 
AR Path="/65C8DC1F" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DC1F" Ref="C40"  Part="1" 
F 0 "C40" H 8775 4975 50  0000 L CNN
F 1 "0.1u" H 8675 4775 50  0000 L CNN
F 2 "Capacitor_SMD:C_0603_1608Metric" H 8913 4725 50  0001 C CNN
F 3 "~" H 8875 4875 50  0001 C CNN
	1    8875 4875
	-1   0    0    -1  
$EndComp
Wire Wire Line
	8525 4375 8525 4725
Text Notes 6100 5275 2    50   ~ 0
Bootstrap
NoConn ~ 6125 4675
Wire Wire Line
	7575 3875 7525 3875
Wire Wire Line
	7525 4075 7575 4075
Wire Wire Line
	7825 4175 7525 4175
Wire Wire Line
	8125 4175 8125 3975
Wire Wire Line
	8125 3975 7525 3975
Text GLabel 7575 3875 2    50   Output ~ 0
GLB_A
Text GLabel 7575 4075 2    50   Output ~ 0
GHB_A
Text GLabel 7575 4575 2    50   Output ~ 0
GHA_A
Text GLabel 7575 4775 2    50   Output ~ 0
GLA_A
Wire Wire Line
	7575 4775 7525 4775
$Comp
L SMMD_ver.2.0-rescue:D-Device D?
U 1 1 65C8DC09
P 7975 4875
AR Path="/646793A7/65C8DC09" Ref="D?"  Part="1" 
AR Path="/65C8DC09" Ref="D?"  Part="1" 
AR Path="/658A5421/65C8DC09" Ref="D11"  Part="1" 
F 0 "D11" H 7975 4775 50  0000 C CNN
F 1 "SS204FL" H 7975 4700 50  0000 C CNN
F 2 "Diode_SMD:D_MELF" H 7975 4875 50  0001 C CNN
F 3 "~" H 7975 4875 50  0001 C CNN
	1    7975 4875
	1    0    0    -1  
$EndComp
Wire Wire Line
	7825 4875 7725 4875
Wire Wire Line
	8125 4875 8225 4875
NoConn ~ 7525 4975
Text GLabel 6075 4175 0    50   Input ~ 0
PWM_A
Text GLabel 6075 4575 0    50   Input ~ 0
PHASE_A
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DBFE
P 4725 5550
AR Path="/646793A7/65C8DBFE" Ref="#PWR?"  Part="1" 
AR Path="/65C8DBFE" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DBFE" Ref="#PWR085"  Part="1" 
F 0 "#PWR085" H 4725 5350 50  0001 C CNN
F 1 "GNDPWR" H 4729 5396 50  0000 C CNN
F 2 "" H 4725 5500 50  0001 C CNN
F 3 "" H 4725 5500 50  0001 C CNN
	1    4725 5550
	-1   0    0    -1  
$EndComp
Wire Wire Line
	4725 4775 4725 5550
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DBF7
P 8525 5550
AR Path="/646793A7/65C8DBF7" Ref="#PWR?"  Part="1" 
AR Path="/65C8DBF7" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DBF7" Ref="#PWR096"  Part="1" 
F 0 "#PWR096" H 8525 5350 50  0001 C CNN
F 1 "GNDPWR" H 8529 5396 50  0000 C CNN
F 2 "" H 8525 5500 50  0001 C CNN
F 3 "" H 8525 5500 50  0001 C CNN
	1    8525 5550
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DBF1
P 8875 5550
AR Path="/646793A7/65C8DBF1" Ref="#PWR?"  Part="1" 
AR Path="/65C8DBF1" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DBF1" Ref="#PWR098"  Part="1" 
F 0 "#PWR098" H 8875 5350 50  0001 C CNN
F 1 "GNDPWR" H 8879 5396 50  0000 C CNN
F 2 "" H 8875 5500 50  0001 C CNN
F 3 "" H 8875 5500 50  0001 C CNN
	1    8875 5550
	-1   0    0    -1  
$EndComp
Wire Wire Line
	8875 4375 8525 4375
Wire Wire Line
	8875 5550 8875 5025
Wire Wire Line
	8875 4725 8875 4375
Connection ~ 8525 4375
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DBE6
P 9275 5550
AR Path="/646793A7/65C8DBE6" Ref="#PWR?"  Part="1" 
AR Path="/65C8DBE6" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DBE6" Ref="#PWR0100"  Part="1" 
F 0 "#PWR0100" H 9275 5350 50  0001 C CNN
F 1 "GNDPWR" H 9279 5396 50  0000 C CNN
F 2 "" H 9275 5500 50  0001 C CNN
F 3 "" H 9275 5500 50  0001 C CNN
	1    9275 5550
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DBE0
P 4975 3975
AR Path="/646793A7/65C8DBE0" Ref="#PWR?"  Part="1" 
AR Path="/65C8DBE0" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DBE0" Ref="#PWR087"  Part="1" 
F 0 "#PWR087" H 4975 3775 50  0001 C CNN
F 1 "GNDPWR" H 4979 3821 50  0000 C CNN
F 2 "" H 4975 3925 50  0001 C CNN
F 3 "" H 4975 3925 50  0001 C CNN
	1    4975 3975
	-1   0    0    -1  
$EndComp
Wire Wire Line
	8125 4475 8125 4675
Wire Wire Line
	7525 4675 8125 4675
Text GLabel 8225 4675 2    50   Output ~ 0
SA_A
Wire Wire Line
	8125 4675 8225 4675
Connection ~ 8125 4675
Wire Wire Line
	8225 3975 8125 3975
Connection ~ 8125 3975
Wire Wire Line
	7525 3775 9275 3775
Text GLabel 8225 3975 2    50   Output ~ 0
SB_A
Connection ~ 14775 4575
Wire Wire Line
	15575 5075 15525 5075
Wire Wire Line
	15575 4125 15525 4125
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DBCA
P 13425 5575
AR Path="/646793A7/65C8DBCA" Ref="#PWR?"  Part="1" 
AR Path="/65C8DBCA" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DBCA" Ref="#PWR0107"  Part="1" 
F 0 "#PWR0107" H 13425 5375 50  0001 C CNN
F 1 "GNDPWR" H 13429 5421 50  0000 C CNN
F 2 "" H 13425 5525 50  0001 C CNN
F 3 "" H 13425 5525 50  0001 C CNN
	1    13425 5575
	-1   0    0    -1  
$EndComp
Connection ~ 12975 4775
Wire Wire Line
	13175 4775 12975 4775
Connection ~ 13875 4775
Wire Wire Line
	13675 4775 13875 4775
Connection ~ 13425 5525
Wire Wire Line
	13425 3775 12875 3775
Connection ~ 13425 3775
Wire Wire Line
	13975 3775 13425 3775
Wire Wire Line
	13875 4575 13875 4775
Wire Wire Line
	12975 4575 12975 4775
Wire Wire Line
	14775 5175 14775 5275
Wire Wire Line
	12075 5175 12075 5275
Wire Wire Line
	12025 4225 12025 4325
Wire Wire Line
	14775 4225 14775 4325
Wire Wire Line
	11325 5075 11275 5075
Wire Wire Line
	11325 4125 11275 4125
Connection ~ 12025 4575
$Comp
L SMMD_ver.2.0-rescue:+BATT-power #PWR?
U 1 1 65C8DB93
P 13425 3725
AR Path="/646793A7/65C8DB93" Ref="#PWR?"  Part="1" 
AR Path="/65C8DB93" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DB93" Ref="#PWR0106"  Part="1" 
F 0 "#PWR0106" H 13425 3575 50  0001 C CNN
F 1 "+BATT" H 13440 3898 50  0000 C CNN
F 2 "" H 13425 3725 50  0001 C CNN
F 3 "" H 13425 3725 50  0001 C CNN
	1    13425 3725
	-1   0    0    -1  
$EndComp
Wire Wire Line
	13425 5575 13425 5525
Wire Wire Line
	13425 3725 13425 3775
Connection ~ 12975 4225
Wire Wire Line
	12975 4225 12775 4225
Wire Wire Line
	12025 4425 12025 4325
Connection ~ 12025 4425
Wire Wire Line
	12175 4425 12025 4425
Connection ~ 12025 4325
Wire Wire Line
	12175 4325 12025 4325
Connection ~ 12975 4575
Wire Wire Line
	12025 4225 12175 4225
Wire Wire Line
	12025 4575 12025 4425
Wire Wire Line
	12975 4575 12025 4575
Connection ~ 13975 5525
Wire Wire Line
	12075 5375 12075 5525
Connection ~ 12075 5375
Wire Wire Line
	12075 5275 12075 5375
Connection ~ 12075 5275
Wire Wire Line
	12075 5375 12175 5375
Wire Wire Line
	12075 5275 12175 5275
Wire Wire Line
	12075 5175 12175 5175
Wire Wire Line
	12875 5175 12775 5175
Wire Wire Line
	12875 5075 12875 5175
Wire Wire Line
	12775 5075 12875 5075
Wire Wire Line
	12975 5275 12775 5275
Wire Wire Line
	12975 4125 12975 4225
Wire Wire Line
	12775 4125 12975 4125
Wire Wire Line
	12875 4325 12775 4325
Wire Wire Line
	14075 4325 13975 4325
Connection ~ 13875 4575
Wire Wire Line
	14775 4425 14775 4575
Connection ~ 14775 4425
Wire Wire Line
	14775 4325 14775 4425
Connection ~ 14775 4325
Wire Wire Line
	14775 4575 13875 4575
Wire Wire Line
	14775 4425 14675 4425
Wire Wire Line
	14775 4325 14675 4325
Wire Wire Line
	14775 4225 14675 4225
Wire Wire Line
	13875 4225 13875 4125
Connection ~ 13875 4225
Wire Wire Line
	14075 4225 13875 4225
Wire Wire Line
	13875 4125 14075 4125
Wire Wire Line
	14075 5275 13875 5275
Wire Wire Line
	14775 5375 14775 5525
Connection ~ 14775 5375
Wire Wire Line
	14775 5275 14775 5375
Connection ~ 14775 5275
Wire Wire Line
	14775 5525 13975 5525
Wire Wire Line
	14775 5375 14675 5375
Wire Wire Line
	14775 5275 14675 5275
Wire Wire Line
	14675 5175 14775 5175
Wire Wire Line
	13975 5175 13975 5525
Connection ~ 13975 5175
Wire Wire Line
	14075 5175 13975 5175
Wire Wire Line
	13975 5075 13975 5175
Wire Wire Line
	14075 5075 13975 5075
$Comp
L 64PWM-rescue:IRFS7730-FET-Rev.α_Atmega64-rescue U?
U 1 1 65C8DB55
P 12475 5675
AR Path="/646793A7/65C8DB55" Ref="U?"  Part="1" 
AR Path="/65C8DB55" Ref="U?"  Part="1" 
AR Path="/658A5421/65C8DB55" Ref="U7"  Part="1" 
F 0 "U7" H 12475 6540 50  0000 C CNN
F 1 "IRFS7730" H 12475 6449 50  0000 C CNN
F 2 "つよつよFET:D2PAK-7PIN" H 12475 5675 50  0001 C CNN
F 3 "" H 12475 5675 50  0001 C CNN
	1    12475 5675
	1    0    0    -1  
$EndComp
$Comp
L 64PWM-rescue:IRFS7730-FET-Rev.α_Atmega64-rescue U?
U 1 1 65C8DB4F
P 14375 5675
AR Path="/646793A7/65C8DB4F" Ref="U?"  Part="1" 
AR Path="/65C8DB4F" Ref="U?"  Part="1" 
AR Path="/658A5421/65C8DB4F" Ref="U11"  Part="1" 
F 0 "U11" H 14375 6540 50  0000 C CNN
F 1 "IRFS7730" H 14375 6449 50  0000 C CNN
F 2 "つよつよFET:D2PAK-7PIN" H 14375 5675 50  0001 C CNN
F 3 "" H 14375 5675 50  0001 C CNN
	1    14375 5675
	-1   0    0    -1  
$EndComp
$Comp
L 64PWM-rescue:IRFS7730-FET-Rev.α_Atmega64-rescue U?
U 1 1 65C8DB49
P 12475 4725
AR Path="/646793A7/65C8DB49" Ref="U?"  Part="1" 
AR Path="/65C8DB49" Ref="U?"  Part="1" 
AR Path="/658A5421/65C8DB49" Ref="U6"  Part="1" 
F 0 "U6" H 12475 5590 50  0000 C CNN
F 1 "IRFS7730" H 12475 5499 50  0000 C CNN
F 2 "つよつよFET:D2PAK-7PIN" H 12475 4725 50  0001 C CNN
F 3 "file:///C:/Users/User/Downloads/A3921-Datasheet.pdf" H 12475 4725 50  0001 C CNN
	1    12475 4725
	1    0    0    -1  
$EndComp
$Comp
L 64PWM-rescue:IRFS7730-FET-Rev.α_Atmega64-rescue U?
U 1 1 65C8DB43
P 14375 4725
AR Path="/646793A7/65C8DB43" Ref="U?"  Part="1" 
AR Path="/65C8DB43" Ref="U?"  Part="1" 
AR Path="/658A5421/65C8DB43" Ref="U10"  Part="1" 
F 0 "U10" H 14375 5590 50  0000 C CNN
F 1 "IRFS7730" H 14375 5499 50  0000 C CNN
F 2 "つよつよFET:D2PAK-7PIN" H 14375 4725 50  0001 C CNN
F 3 "" H 14375 4725 50  0001 C CNN
	1    14375 4725
	-1   0    0    -1  
$EndComp
Text GLabel 15575 4125 2    50   Input ~ 0
GHB_A
Text GLabel 15625 4575 2    50   Input ~ 0
SB_A
Text GLabel 11275 4575 0    50   Input ~ 0
SA_A
Text GLabel 11275 5075 0    50   Input ~ 0
GLA_A
Text GLabel 11275 4125 0    50   Input ~ 0
GHA_A
Text GLabel 15575 5075 2    50   Input ~ 0
GLB_A
$Comp
L SMMD_ver.2.0-rescue:Jumper_NO_Small-Device JP?
U 1 1 65C8DB37
P 5200 3775
AR Path="/646793A7/65C8DB37" Ref="JP?"  Part="1" 
AR Path="/65C8DB37" Ref="JP?"  Part="1" 
AR Path="/658A5421/65C8DB37" Ref="JP1"  Part="1" 
F 0 "JP1" H 5025 3725 50  0000 C CNN
F 1 "dead_6us" H 5225 3650 50  0000 C CNN
F 2 "Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm" H 5200 3775 50  0001 C CNN
F 3 "~" H 5200 3775 50  0001 C CNN
	1    5200 3775
	1    0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:TestPoint-Connector TP?
U 1 1 65C8DB31
P 4725 3550
AR Path="/646793A7/65C8DB31" Ref="TP?"  Part="1" 
AR Path="/65C8DB31" Ref="TP?"  Part="1" 
AR Path="/658A5421/65C8DB31" Ref="TP1"  Part="1" 
F 0 "TP1" H 4783 3668 50  0000 L CNN
F 1 "V5_A" H 4775 3550 50  0000 L CNN
F 2 "ふっと:Test Point" H 4925 3550 50  0001 C CNN
F 3 "~" H 4925 3550 50  0001 C CNN
	1    4725 3550
	1    0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:TestPoint-Connector VREGA?
U 1 1 65C8DB2B
P 8875 4325
AR Path="/646793A7/65C8DB2B" Ref="VREGA?"  Part="1" 
AR Path="/65C8DB2B" Ref="VREGA?"  Part="1" 
AR Path="/658A5421/65C8DB2B" Ref="VREGA1"  Part="1" 
F 0 "VREGA1" H 8933 4443 50  0000 L CNN
F 1 "bt" H 8925 4325 50  0000 L CNN
F 2 "ふっと:Test Point" H 9075 4325 50  0001 C CNN
F 3 "~" H 9075 4325 50  0001 C CNN
	1    8875 4325
	1    0    0    -1  
$EndComp
Wire Wire Line
	8875 4375 8875 4325
Connection ~ 8875 4375
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 65C8DB23
P 7725 5375
AR Path="/646793A7/65C8DB23" Ref="C?"  Part="1" 
AR Path="/65C8DB23" Ref="C?"  Part="1" 
AR Path="/658A5421/65C8DB23" Ref="C32"  Part="1" 
F 0 "C32" H 7610 5329 50  0000 R CNN
F 1 "0.1u 50V" H 7610 5420 50  0000 R CNN
F 2 "Capacitor_SMD:C_0603_1608Metric" H 7763 5225 50  0001 C CNN
F 3 "~" H 7725 5375 50  0001 C CNN
	1    7725 5375
	-1   0    0    1   
$EndComp
Wire Wire Line
	7725 5225 7725 5175
Connection ~ 7725 4875
Wire Wire Line
	7725 4875 7525 4875
Wire Wire Line
	7725 5525 7725 5550
$Comp
L SMMD_ver.2.0-rescue:GNDPWR-power #PWR?
U 1 1 65C8DB19
P 7725 5550
AR Path="/646793A7/65C8DB19" Ref="#PWR?"  Part="1" 
AR Path="/65C8DB19" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/65C8DB19" Ref="#PWR092"  Part="1" 
F 0 "#PWR092" H 7725 5350 50  0001 C CNN
F 1 "GNDPWR" H 7729 5396 50  0000 C CNN
F 2 "" H 7725 5500 50  0001 C CNN
F 3 "" H 7725 5500 50  0001 C CNN
	1    7725 5550
	-1   0    0    -1  
$EndComp
Wire Wire Line
	7525 4475 7825 4475
Wire Wire Line
	7525 4575 7575 4575
Text Notes 14225 10525 0    197  ~ 39
Power part
Text Notes 11975 10275 0    197  ~ 39
SUMO_MD_Ver.2.0
$Comp
L SMMD_ver.2.0-rescue:C-Device C?
U 1 1 661B4835
P 8525 8275
AR Path="/646793A7/661B4835" Ref="C?"  Part="1" 
AR Path="/661B4835" Ref="C?"  Part="1" 
AR Path="/658A5421/661B4835" Ref="C39"  Part="1" 
F 0 "C39" H 8425 8375 50  0000 L CNN
F 1 "22u" H 8325 8175 50  0000 L CNN
F 2 "Capacitor_SMD:C_0603_1608Metric" H 8563 8125 50  0001 C CNN
F 3 "~" H 8525 8275 50  0001 C CNN
	1    8525 8275
	-1   0    0    -1  
$EndComp
Text Notes 5525 2500 0    50   ~ 0
Consider and consider the DC voltage bias characteristics of MLCC
Wire Notes Line
	15975 6575 15975 9900
Wire Notes Line width 39 style solid rgb(255, 0, 255)
	475  6575 15975 6575
Wire Notes Line width 39 style solid rgb(255, 0, 255)
	475  9900 15975 9900
Wire Notes Line width 39 style solid rgb(255, 0, 255)
	4200 9850 4200 500 
Wire Notes Line width 39 style solid rgb(255, 0, 255)
	9850 9875 9850 500 
Wire Notes Line
	9850 525  9825 525 
$Sheet
S 9225 9975 2250 1250
U 660C47C6
F0 "Sheet660C47C5" 50
F1 "ss.sch" 50
$EndSheet
$Comp
L SMMD_ver.2.0-rescue:+5V-power #PWR?
U 1 1 663EE602
P 2600 3150
AR Path="/646793A7/663EE602" Ref="#PWR?"  Part="1" 
AR Path="/663EE602" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/663EE602" Ref="#PWR078"  Part="1" 
F 0 "#PWR078" H 2600 3000 50  0001 C CNN
F 1 "+5V" H 2615 3323 50  0000 C CNN
F 2 "" H 2600 3150 50  0001 C CNN
F 3 "" H 2600 3150 50  0001 C CNN
	1    2600 3150
	-1   0    0    -1  
$EndComp
$Comp
L SMMD_ver.2.0-rescue:GND-power #PWR?
U 1 1 6643636C
P 2600 3550
AR Path="/62C2CE4F/6643636C" Ref="#PWR?"  Part="1" 
AR Path="/6643636C" Ref="#PWR?"  Part="1" 
AR Path="/624D0384/6643636C" Ref="#PWR?"  Part="1" 
AR Path="/646E8716/6643636C" Ref="#PWR?"  Part="1" 
AR Path="/646793A7/6643636C" Ref="#PWR?"  Part="1" 
AR Path="/658A5421/6643636C" Ref="#PWR079"  Part="1" 
F 0 "#PWR079" H 2600 3300 50  0001 C CNN
F 1 "GND" H 2605 3377 50  0000 C CNN
F 2 "" H 2600 3550 50  0001 C CNN
F 3 "" H 2600 3550 50  0001 C CNN
	1    2600 3550
	1    0    0    -1  
$EndComp
Wire Wire Line
	2600 3375 2600 3550
Wire Wire Line
	2600 3275 2600 3150
Wire Wire Line
	11275 4575 12025 4575
Wire Wire Line
	11625 4125 12175 4125
Wire Wire Line
	11625 5075 12175 5075
Wire Wire Line
	14775 4575 15625 4575
Wire Wire Line
	14675 4125 15225 4125
Wire Wire Line
	14675 5075 15225 5075
Wire Wire Line
	10225 8175 10225 8925
Wire Wire Line
	10225 7025 10225 7875
Wire Wire Line
	10225 3675 10225 4525
Wire Wire Line
	10225 4825 10225 5575
Wire Wire Line
	7525 7775 8525 7775
NoConn ~ 7525 7675
Wire Wire Line
	7525 4375 8525 4375
NoConn ~ 7525 4275
$EndSCHEMATC
