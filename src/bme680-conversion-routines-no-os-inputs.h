/*
 *	Copyright (c) 2021-2026, Signaloid.
 *
 *	Permission is hereby granted, free of charge, to any person obtaining a copy
 *	of this software and associated documentation files (the "Software"), to deal
 *	in the Software without restriction, including without limitation the rights
 *	to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *	copies of the Software, and to permit persons to whom the Software is
 *	furnished to do so, subject to the following conditions:
 *
 *	The above copyright notice and this permission notice shall be included in all
 *	copies or substantial portions of the Software.
 *
 *	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *	SOFTWARE.
 */

#pragma once

/*
 *	Calibration constants for the NO_OS build, so that it needs no files.
 *
 *	These are row 0 (the first row, the default for `-n`) of the files
 *	`inputs/BME680-par-t1.csv` to `-t3.csv`, `-p1.csv` to `-p10.csv` and
 *	`-h1.csv` to `-h7.csv`. The ADC trace files are not needed, because the
 *	NO_OS default run uses the default raw ADC values.
 *
 *	To regenerate, read the first line of each file and write it out as a
 *	float literal in the same order (t1..t3, p1..p10, h1..h7).
 */
static const float kNoOSTemperatureParameters[] = {
	26372.0f,
	26190.0f,
	3.0f,
};

static const float kNoOSPressureParameters[] = {
	36338.0f,
	-10432.0f,
	88.0f,
	7194.0f,
	-94.0f,
	30.0f,
	43.0f,
	-2770.0f,
	-2546.0f,
	30.0f,
};

static const float kNoOSHumidityParameters[] = {
	785.0f,
	1009.0f,
	0.0f,
	45.0f,
	20.0f,
	120.0f,
	-100.0f,
};
