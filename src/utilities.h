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

#include <stdlib.h>
#include <stdbool.h>
#include <inttypes.h>
#include "common.h"
#include "kernel.h"

typedef struct CommandLineArguments
{
	/*
	 *	Common command-line arguments, defined in "common.h".
	 */
	CommonCommandLineArguments  common;
	/*
	 *	Parameters consumed by the kernels.
	 */
	KernelParameters            kernelParameters;
	/*
	 *	Path and prefix of files containing the calibration constants of BME680.
	 */
	char                        calibrationConstantsPathPrefix[kCommonConstantMaxCharsPerFilepath];
	/*
	 *	Path and prefix of files containing raw ADC measurements from BME680 sensors.
	 */
	char                        measurementsPathPrefix[kCommonConstantMaxCharsPerFilepath];
	/*
	 *	Index of BME680 device to load calibration parameters from (five different BME680 devices available).
	 */
	int                         indexForCalibrationParameters;
} CommandLineArguments;

/**
 *	@brief	Print out command line usage.
 */
void
printUsage(void);

/**
 *	@brief	Get command line arguments.
 *
 *	@param	argc		: Argument count from `main()`.
 *	@param	argv		: Argument vector from `main()`.
 *	@param	arguments	: Pointer to struct to store arguments.
 *	@return			: `kCommonConstantReturnTypeSuccess` if successful, else `kCommonConstantReturnTypeError`.
 */
CommonConstantReturnType
getCommandLineArguments(int argc, char *  argv[], CommandLineArguments *  arguments);

#ifdef NO_OS_AVAILABLE

/**
 *	@brief	Set the hard-coded command-line arguments used by the no-OS build.
 *
 *		This is the single place to change the configuration that no-OS
 *		runs use, since those runs cannot be given command-line arguments.
 *		Fields not set here keep the values from
 *		`setDefaultCommandLineArguments()`.
 *
 *	@param	arguments	: command-line arguments pointer.
 *	@return			: `kCommonConstantReturnTypeSuccess` if successful,
 *					else `kCommonConstantReturnTypeError`.
 */
CommonConstantReturnType
setNoOSCommandLineArguments(CommandLineArguments * arguments);
#endif

/**
 *	@brief	Set the default values for the command-line arguments.
 *
 *	@param	arguments	: command-line arguments pointer.
 *	@return			: `kCommonConstantReturnTypeSuccess` if successful, else `kCommonConstantReturnTypeError`.
 */
CommonConstantReturnType
setDefaultCommandLineArguments(CommandLineArguments * arguments);

/**
 *	@brief	Load the BME680 calibration parameters and, if enabled, the input raw ADC values
 *		from the ADC trace files into `arguments->kernelParameters`.
 *
 *	@param	arguments	: Pointer to the command-line arguments struct.
 *	@return			: `kCommonConstantReturnTypeSuccess` if successful, else `kCommonConstantReturnTypeError`.
 */
CommonConstantReturnType
loadInputs(CommandLineArguments * arguments);

/**
 *	@brief	Load a value from a one-column CSV file into the variable pointed by `returnValuePtr`.
 *
 *	@param	filename	: Path to the CSV file.
 *	@param	chosenRowNumber	: Row number of the value to be returned within the CSV file.
 *	@param	returnValuePtr	: Pointer to the variable to load the value read from CSV file.
 *	@return			: `kCommonConstantReturnTypeSuccess` if successful, else `kCommonConstantReturnTypeError`.
 */
CommonConstantReturnType
loadNthFloatFromPath(const char * filename, uint64_t chosenRowNumber, float *  returnValuePtr);
