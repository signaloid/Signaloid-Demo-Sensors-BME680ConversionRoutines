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

#include <stdint.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <uxhw.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>
#include "bme680.h"
#include "utilities.h"
#include "common.h"
#include "kernel.h"

#ifdef NO_OS_AVAILABLE

void
returnZeroNoOS(void);
#endif

int
main(int argc, char *  argv[])
{
	CommandLineArguments arguments = (CommandLineArguments) { 0 };
	/*
	 *	Variable `outputVariables[0]` corresponds to the converted temperature reading.
	 *	Variable `outputVariables[1]` corresponds to the converted pressure reading.
	 *	Variable `outputVariables[2]` corresponds to the converted humidity reading.
	 */
	float                           outputVariables[kOutputVariableIndexMax] = { 0 };
	const char *                    outputVariableNames[kOutputVariableIndexMax] = {
		"temperature",
		"pressure",
		"humidity"
	};
	const char *                    outputVariableDescriptions[kOutputVariableIndexMax] = {
		"Temperature reading with uncertainty of BME680 sensor ",
		"Pressure reading with uncertainty of BME680 sensor",
		"Humidity reading with uncertainty of BME680 sensor"
	};
	const kOutputVariableTypeIndex  outputVariableTypes[kOutputVariableIndexMax] = {
		[kOutputVariableIndexForTemperature]    = kOutputVariableTypeDistribution,
		[kOutputVariableIndexForPressure]       = kOutputVariableTypeDistribution,
		[kOutputVariableIndexForHumidity]       = kOutputVariableTypeDistribution
	};
	float *                         monteCarloOutputSamples         = NULL;
	MeanAndVariance                 monteCarloOutputMeanAndVariance = { 0 };
	clock_t                         start                   = 0;
	clock_t                         end                     = 0;
	float                           cpuTimeUsedInSeconds    = 0;

	/*
	 *	Get command line arguments.
	 */
	if (getCommandLineArguments(argc, argv, &arguments) != kCommonConstantReturnTypeSuccess)
	{
		return EXIT_FAILURE;
	}

	/*
	 *	Load inputs.
	 */
	if (loadInputs(&arguments) != kCommonConstantReturnTypeSuccess)
	{
		return EXIT_FAILURE;
	}

	/*
	 *	Allocate for `monteCarloOutputSamples` if in Monte Carlo mode.
	 */
	if (arguments.common.isMonteCarloMode)
	{
		monteCarloOutputSamples = (float *) checkedMalloc(
			arguments.common.numberOfMonteCarloIterations * sizeof(float),
			__FILE__,
			__LINE__
		);
	}

	const bool isScalarOutputSelected = isSelectedOutputScalar(&arguments.common, outputVariableTypes, kOutputVariableIndexMax);

	/*
	 *	Start timing if timing is enabled.
	 */
	if (arguments.common.isTimingEnabled)
	{
		start = clock();
	}

	/*
	 *	Dispatch to the mode-specific kernel. The Monte Carlo loop (when applicable) lives inside
	 *	`BME680CalculateOutputMonteCarlo`. UxHw mode runs a single distributional evaluation inside
	 *	`BME680CalculateOutputUxHw`.
	 */
	if (arguments.common.isMonteCarloMode)
	{
		BME680CalculateOutputMonteCarlo(
			&arguments.kernelParameters,
			arguments.common.outputSelect,
			arguments.common.numberOfMonteCarloIterations,
			outputVariables,
			monteCarloOutputSamples
		);

		/*
		 *	Approximate the cost of the third phase of Monte Carlo (post-processing),
		 *	by calculating the mean and variance.
		 */
		if (!isScalarOutputSelected)
		{
			monteCarloOutputMeanAndVariance = calculateMeanAndVarianceOfFloatSamples(
				monteCarloOutputSamples,
				arguments.common.numberOfMonteCarloIterations
			);

			/*
			 *	The result is only computed to account for its cost in the timing.
			 */
			(void) monteCarloOutputMeanAndVariance;
		}
	}
	else
	{
		BME680CalculateOutputUxHw(&arguments.kernelParameters, arguments.common.outputSelect, outputVariables);
	}

	/*
	 *	Stop timing if timing is enabled.
	 */
	if (arguments.common.isTimingEnabled)
	{
		end = clock();
		cpuTimeUsedInSeconds = ((double) (end - start)) / CLOCKS_PER_SEC;
	}

	/*
	 *	Convert float output arrays to double for submodule printing functions.
	 */
	double doubleOutputVariables[kOutputVariableIndexMax];

	for (size_t ii = 0; ii < kOutputVariableIndexMax; ii++)
	{
		doubleOutputVariables[ii] = (double) outputVariables[ii];
	}

	double * doubleMCSamples = NULL;

	if (arguments.common.isMonteCarloMode)
	{
		doubleMCSamples = (double *) checkedMalloc(
			arguments.common.numberOfMonteCarloIterations * sizeof(double),
			__FILE__,
			__LINE__
		);

		for (size_t ii = 0; ii < arguments.common.numberOfMonteCarloIterations; ii++)
		{
			doubleMCSamples[ii] = (double) monteCarloOutputSamples[ii];
		}
	}

	const char * applicationDescription = "BME680 Conversion Routines";

	/*
	 *	Print json outputs if in JSON output mode.
	 */
	if (arguments.common.isOutputJSONMode)
	{
		printJSONFormattedOutput(
			&arguments.common,
			doubleMCSamples,
			doubleOutputVariables,
			outputVariableNames,
			kOutputVariableIndexMax,
			applicationDescription,
			outputVariableTypes
		);
	}
	/*
	 *	Print human-consumable output if not in JSON output mode.
	 */
	else
	{
		printHumanConsumableOutput(
			&arguments.common,
			kOutputVariableIndexMax,
			doubleOutputVariables,
			outputVariableNames,
			outputVariableDescriptions,
			doubleMCSamples,
			outputVariableTypes
		);
	}

	free(doubleMCSamples);

	/*
	 *	Print timing if timing is enabled.
	 */
	if (arguments.common.isTimingEnabled)
	{
		printf("\nCPU time used: %lf seconds\n", cpuTimeUsedInSeconds);
	}

	/*
	 *	Save Monte Carlo data to "data.out" if in Monte Carlo mode.
	 */
	if (arguments.common.isMonteCarloMode)
	{
		saveMonteCarloFloatDataToDataDotOutFile(
			monteCarloOutputSamples,
			(uint64_t) (cpuTimeUsedInSeconds * 1000000),
			isScalarOutputSelected ? 1 : arguments.common.numberOfMonteCarloIterations
		);
	}
	/*
	 *	Save outputs to file if not in Monte Carlo mode and write to file is enabled.
	 */
	else
	{
		if (arguments.common.isWriteToFileEnabled)
		{
			if (writeOutputFloatDistributionsToCSV(
					arguments.common.outputFilePath,
					outputVariables,
					outputVariableNames,
					kOutputVariableIndexMax
			))
			{
				fprintf(stderr, "Error: Could not write to output CSV file \"%s\".\n", arguments.common.outputFilePath);

				return EXIT_FAILURE;
			}
		}
	}

	/*
	 *	Free allocations
	 */
	if (arguments.common.isMonteCarloMode)
	{
		free(monteCarloOutputSamples);
	}

#ifdef NO_OS_AVAILABLE
	returnZeroNoOS();
#else

	return EXIT_SUCCESS;

#endif
}
