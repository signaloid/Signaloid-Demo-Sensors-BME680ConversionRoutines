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

#include <math.h>
#include <stdbool.h>
#include <uxhw.h>
#include "bme680.h"
#include "common.h"
#include "kernel.h"
#include "bme680-conversion-routines-uxhw.h"
#include "bme680-conversion-routines-monte-carlo.h"


void
BME680SetInputVariablesViaUxHwCall(const KernelParameters * parameters, float *  inputVariables)
{
	if (!parameters->isInputFromFileEnabled && !parameters->isInputSetFromCommandLine[kInputVariableIndexForTemperatureRawADCValue])
	{
		inputVariables[kInputVariableIndexForTemperatureRawADCValue] = UxHwFloatUniformDist(
			kBME680ConstantsTemperatureRawADCValueLowerBound,
			kBME680ConstantsTemperatureRawADCValueUpperBound
		);
	}

	if (!parameters->isInputFromFileEnabled && !parameters->isInputSetFromCommandLine[kInputVariableIndexForPressureRawADCValue])
	{
		inputVariables[kInputVariableIndexForPressureRawADCValue] = UxHwFloatUniformDist(
			kBME680ConstantsPressureRawADCValueLowerBound,
			kBME680ConstantsPressureRawADCValueUpperBound
		);
	}

	if (!parameters->isInputFromFileEnabled && !parameters->isInputSetFromCommandLine[kInputVariableIndexForHumidityRawADCValue])
	{
		inputVariables[kInputVariableIndexForHumidityRawADCValue] = UxHwFloatUniformDist(
			kBME680ConstantsHumidityRawADCValueLowerBound,
			kBME680ConstantshumidityRawADCValueUpperBound
		);
	}

	return;
}

void
BME680_calculateOutput(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	float *                     inputVariables,
	float *                     outputVariables)
{
	const float *   temperatureParameters   = parameters->temperatureParameters;
	const float *   pressureParameters      = parameters->pressureParameters;
	const float *   humidityParameters      = parameters->humidityParameters;

	bool calculateAllOutputs = (outputSelect == kOutputVariableIndexMax);

	/*
	 *	Not guarded because we need temperature calculation in all cases.
	 */
	outputVariables[kOutputVariableIndexForTemperature] = calc_temperature(
		inputVariables[kInputVariableIndexForTemperatureRawADCValue],
		temperatureParameters[0],
		temperatureParameters[1],
		temperatureParameters[2]
	);

	if (calculateAllOutputs || (outputSelect == kOutputVariableIndexForPressure))
	{
		outputVariables[kOutputVariableIndexForPressure] = calc_pressure(
			inputVariables[kInputVariableIndexForPressureRawADCValue],
			outputVariables[kOutputVariableIndexForTemperature],
			pressureParameters[0],
			pressureParameters[1],
			pressureParameters[2],
			pressureParameters[3],
			pressureParameters[4],
			pressureParameters[5],
			pressureParameters[6],
			pressureParameters[7],
			pressureParameters[8],
			pressureParameters[9]
		                                                   ) / 1000;
	}

	if (calculateAllOutputs || (outputSelect == kOutputVariableIndexForHumidity))
	{
		outputVariables[kOutputVariableIndexForHumidity] = calc_humidity(
			inputVariables[kInputVariableIndexForHumidityRawADCValue],
			outputVariables[kOutputVariableIndexForTemperature],
			humidityParameters[0],
			humidityParameters[1],
			humidityParameters[2],
			humidityParameters[3],
			humidityParameters[4],
			humidityParameters[5],
			humidityParameters[6]
		);
	}

	return;
}

void
BME680CalculateOutputUxHw(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	float *                     outputVariables)
{
	bme680ConversionRoutinesUxHw(parameters, outputSelect, outputVariables);

	return;
}

void
BME680CalculateOutputMonteCarlo(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	size_t                      numberOfMonteCarloIterations,
	float *                     outputVariables,
	float *                     monteCarloOutputSamples)
{
	bme680ConversionRoutinesMonteCarlo(
		parameters,
		outputSelect,
		numberOfMonteCarloIterations,
		outputVariables,
		monteCarloOutputSamples
	);

	return;
}
