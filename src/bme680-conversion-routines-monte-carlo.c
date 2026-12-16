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

#include <stddef.h>
#include "bme680-conversion-routines-monte-carlo.h"
#include "kernel.h"

void
bme680ConversionRoutinesMonteCarlo(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	size_t                      numberOfMonteCarloIterations,
	float *                     outputVariables,
	float *                     monteCarloOutputSamples)
{
	float inputVariables[kInputVariableIndexMax];

	/*
	 *	Copy the input values by element (not `memcpy`), so that a value loaded
	 *	from the ADC trace files keeps its distribution.
	 */
	for (size_t ii = 0; ii < kInputVariableIndexMax; ii++)
	{
		inputVariables[ii] = parameters->inputVariables[ii];
	}

	for (size_t ii = 0; ii < numberOfMonteCarloIterations; ++ii)
	{
		/*
		 *	Set the inputs that do not hold a fixed value via UxHw calls.
		 */
		BME680SetInputVariablesViaUxHwCall(parameters, inputVariables);

		BME680_calculateOutput(parameters, outputSelect, inputVariables, outputVariables);

		monteCarloOutputSamples[ii] = outputVariables[outputSelect];
	}

	return;
}
