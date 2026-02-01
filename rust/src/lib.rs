use core::ffi::c_int;

/// int rust_fn1(int *x, int n)
///
/// Sums all positive elements.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn rust_fn1(x: *const c_int, n: c_int) -> c_int {
	unsafe {
		if x.is_null() || n <= 0 {
			return 0;
		}

		let slice = core::slice::from_raw_parts(x, n as usize);
		let mut sum: c_int = 0;

		for &v in slice {
			if v > 0 {
				sum = sum.wrapping_add(v); // sum = sum + v;
			}
		}

		sum
	}
}

/// int rust_fn2(int *x, int n)
///
/// Branchless style: sum += (x[i] > 0) * x[i];
#[unsafe(no_mangle)]
pub unsafe extern "C" fn rust_fn2(x: *const c_int, n: c_int) -> c_int {
	unsafe {
		if x.is_null() || n <= 0 {
			return 0;
		}

		let slice = core::slice::from_raw_parts(x, n as usize);
		let mut sum: c_int = 0;

		for &v in slice {
			// (v > 0) as c_int is 1 or 0, matching the C expression.
			let mask = (v > 0) as c_int;
			sum = sum.wrapping_add(mask * v);
		}

		sum
	}
}

/// int rust_fn3(int *x, int n)
///
/// Branchless style: sum += x[i] & -(x[i] > 0);
#[unsafe(no_mangle)]
pub unsafe extern "C" fn rust_fn3(x: *const c_int, n: c_int) -> c_int {
	unsafe {
		if x.is_null() || n <= 0 {
			return 0;
		}

		let slice = core::slice::from_raw_parts(x, n as usize);
		let mut sum: c_int = 0;

		for &v in slice {
			// In C: (x[i] > 0) is 0 or 1, so -(... ) is 0 or -1.
			// In Rust, cast bool -> c_int, then negate.
			let cond: c_int = (v > 0) as c_int;
			let mask: c_int = -cond;
			sum = sum.wrapping_add(v & mask);
		}

		sum
	}
}
