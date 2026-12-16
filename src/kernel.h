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

#include <stdbool.h>
#include <stddef.h>

typedef enum
{
	kInputVariableIndexForTemperatureRawADCValue = 0,
	kInputVariableIndexForPressureRawADCValue,
	kInputVariableIndexForHumidityRawADCValue,
	kInputVariableIndexMax
} InputVariableIndex;

typedef enum
{
	kBME680ConstantsNumberOfTemperatureParameters       = 3,
	kBME680ConstantsNumberOfPressureParameters          = 10,
	kBME680ConstantsNumberOfHumidityParameters          = 7,
	kBME680ConstantsTemperatureRawADCValueLowerBound    = 499072,
	kBME680ConstantsTemperatureRawADCDefaultValue       = 499552,
	kBME680ConstantsTemperatureRawADCValueUpperBound    = 500032,
	kBME680ConstantsPressureRawADCValueLowerBound       = 354512,
	kBME680ConstantsPressureRawADCDefaultValue          = 354672,
	kBME680ConstantsPressureRawADCValueUpperBound       = 354832,
	kBME680ConstantsHumidityRawADCValueLowerBound       = 18995,
	kBME680ConstantsHumidityRawADCDefaultValue          = 19028,
	kBME680ConstantshumidityRawADCValueUpperBound       = 19061,
} BME680Constants;

typedef enum
{
	kOutputVariableIndexForTemperature = 0,
	kOutputVariableIndexForPressure,
	kOutputVariableIndexForHumidity,
	kOutputVariableIndexMax
} OutputVariableIndex;

/**
 *	@brief	Parameters consumed by the kernels. `getCommandLineArguments()` and
 *		`loadInputs()` populate it, so the kernels do not depend on the
 *		demo's `CommandLineArguments`.
 */
typedef struct
{
	/*
	 *	Raw ADC input values, loaded from the ADC trace files or given on the
	 *	command line. Element `i` is used only if `isInputFromFileEnabled` or
	 *	`isInputSetFromCommandLine[i]` is true; otherwise the kernel sets
	 *	input `i` to its default distribution.
	 */
	float   inputVariables[kInputVariableIndexMax];
	/*
	 *	Element `i` is true if `inputVariables[i]` is set from the command line.
	 */
	bool    isInputSetFromCommandLine[kInputVariableIndexMax];
	/*
	 *	True if `inputVariables` is loaded from the raw ADC trace files.
	 */
	bool    isInputFromFileEnabled;
	/*
	 *	Temperature calibration parameters.
	 */
	float   temperatureParameters[kBME680ConstantsNumberOfTemperatureParameters];
	/*
	 *	Pressure calibration parameters.
	 */
	float   pressureParameters[kBME680ConstantsNumberOfPressureParameters];
	/*
	 *	Humidity calibration parameters.
	 */
	float   humidityParameters[kBME680ConstantsNumberOfHumidityParameters];
} KernelParameters;

/**
 *	@brief	Calculate the output of the BME680 conversion routines.
 *
 *	@param	parameters		: Kernel parameters. Supplies the calibration parameters.
 *	@param	outputSelect		: Index of the output to calculate; `kOutputVariableIndexMax` calculates all of them.
 *					  The temperature is always calculated, since the other outputs depend on it.
 *	@param	inputVariables		: The input variables.
 *	@param	outputVariables		: The output variables.
 */
void
BME680_calculateOutput(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	float *                     inputVariables,
	float *                     outputVariables);

/**
 *	@brief	Set distributions for input variables via UxHw calls, except for those that
 *		hold a fixed value (loaded from the ADC trace files or set from the command line).
 *
 *	@param	parameters	: Kernel parameters. Input `i` holds a fixed value if
 *				  `parameters->isInputFromFileEnabled` or
 *				  `parameters->isInputSetFromCommandLine[i]` is true.
 *	@param	inputVariables	: The input variables. Must already hold the fixed values.
 */
void
BME680SetInputVariablesViaUxHwCall(const KernelParameters * parameters, float *  inputVariables);

/**
 *	@brief	UxHw-mode kernel. Evaluates the conversion routines once on distributional inputs.
 *
 *	@param	parameters		: Kernel parameters.
 *	@param	outputSelect		: Index of the output to calculate; `kOutputVariableIndexMax` calculates all of them.
 *	@param	outputVariables		: The output variables.
 */
void
BME680CalculateOutputUxHw(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	float *                     outputVariables);

/**
 *	@brief	Monte Carlo kernel. Runs the conversion routines once per Monte Carlo iteration.
 *
 *	@param	parameters			: Kernel parameters.
 *	@param	outputSelect			: Index of the output whose samples are stored in `monteCarloOutputSamples`.
 *	@param	numberOfMonteCarloIterations	: Number of Monte Carlo iterations to run.
 *	@param	outputVariables			: The output variables.
 *	@param	monteCarloOutputSamples		: Array of `numberOfMonteCarloIterations` floats, filled with samples.
 */
void
BME680CalculateOutputMonteCarlo(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	size_t                      numberOfMonteCarloIterations,
	float *                     outputVariables,
	float *                     monteCarloOutputSamples);
