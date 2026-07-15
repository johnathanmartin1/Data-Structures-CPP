#ifndef VECTOOLS
#define VECTOOLS

/// <summary>
/// A struct containing the data for a split vector.
/// </summary>
/// <typeparam name="T"></typeparam>
template< typename T>
struct vec_halfing_data {

	/// <summary>
	/// The central element of a vector.
	/// </summary>
	T data{};

	/// <summary>
	/// The vector valuyes before the central element.
	/// </summary>
	std::vector<T> lower;

	/// <summary>
	/// The vector values after the central element.
	/// </summary>
	std::vector<T> higher;

	vec_halfing_data() {}

	~vec_halfing_data() {
		
	}
};

/// <summary>
/// A function that splits a vector in half about the central value.
/// </summary>
/// <typeparam name="T"></typeparam>
/// <param name="vec"></param>
/// <returns>a vec_halfing_data</returns>
template <typename T>
vec_halfing_data<T> vec_halfing(std::vector<T>& vec) {

	vec_halfing_data<T> halfs;

	size_t vec_size = vec.size();
	if (vec_size == 1){
		halfs.data = vec[0];

		halfs.lower = {};

		halfs.higher = {};
	}
	else {
		if ((vec_size - 1) % 2 == 1) {

			vec_size = vec_size + 1;
		}

		size_t vec_size_half = (vec_size - 1) / 2;

		std::vector<T> first_half(vec.begin(), vec.begin() + vec_size_half);

		std::vector<T> second_half(vec.begin() + 1 + vec_size_half, vec.end());

		halfs.data = vec[vec_size_half];

		halfs.lower = first_half;

		halfs.higher = second_half;
	}
	return halfs;
}


/// <summary>
/// A function that splits a vector object in half but does not include the first element in the vector.
/// </summary>
/// <typeparam name="T"></typeparam>
/// <param name="vec"></param>
/// <returns>A pair object containg two vector objects which are the first and second half of the oirginal vector</returns>
template <typename T>
std::pair<std::vector<T>, std::vector<T>> vec_half(std::vector<T>& vec) {

	std::pair<std::vector<T>, std::vector<T>> halfs;

	size_t vec_size = vec.size();

	if ((vec_size - 1) % 2 == 1) {

		vec_size = vec_size + 1;
	}

	size_t vec_size_half = (vec_size - 1) / 2;

	std::vector<T> first_half(vec.begin() + 1, vec.begin() + 1 + vec_size_half);

	std::vector<T> second_half(vec.begin() + 1 + vec_size_half, vec.end());

	halfs.first = first_half;

	halfs.second = second_half;

	return halfs;
}

#endif