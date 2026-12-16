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

#include <stddef.h>
#include "kernel.h"

/**
 *	@brief	UxHw-mode calculation. Copies the input values from `parameters`, sets the
 *		remaining inputs as distributions via UxHw calls (see `BME680SetInputVariablesViaUxHwCall()`),
 *		and evaluates the conversion routines once.
 *
 *	@param	parameters		: Kernel parameters.
 *	@param	outputSelect		: Index of the output to calculate; `kOutputVariableIndexMax` calculates all of them.
 *	@param	outputVariables		: The output variables.
 */
void
bme680ConversionRoutinesUxHw(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	float *                     outputVariables);
