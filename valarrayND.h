#ifndef VALARRAY_ND
#define VALARRAY_ND

#include <array>
#include <type_traits>
#include <utility>
#include <numeric>
#include <valarray>

#include <iostream>

namespace cnd
{

enum class arrayLayout
{
    ColMajor, RowMajor
};

// **** This is sketchy, need to look into whether this is safe ****
// Maybe should use private inheritance.....?

// N dimensional array derived from std::valarray.
template<typename T, int ndims, arrayLayout layout = arrayLayout::ColMajor, typename indexType = std::size_t>
class valarrayND : public std::valarray<T>
{
    static_assert(ndims >= 1, "Number of dimensions must be greater than zero." );
    static_assert(std::is_integral<indexType>::value, "Index type must be integral");

    private:
        std::array<indexType, ndims> m_dims;

    public:

        // Inherit the equals operator from valarray
        using std::valarray<T>::operator=;

        // Constructor
        template<class ...Args> requires(sizeof...(Args) == ndims)
        valarrayND(Args... args) 
        {
            indexType i = 0;
            (..., (m_dims[i++] = args));
            this->resize( std::reduce( m_dims.begin(), m_dims.end(), 1, std::multiplies<indexType>() ) );
        }


        // Return dimensions excluding ghost cells
        indexType dimension(const indexType n) const
        { return m_dims[n]; }


        // Return number of dimensions
        indexType numDimensions() const
        { return ndims; }


        // Indexing operations
        template<class ...Args> requires (sizeof...(Args) == ndims)
        inline constexpr T& operator()(Args... args)
        { return (*this)[ index(args...) ]; }

        template<class ...Args> requires (sizeof...(Args) == ndims)
        inline constexpr T& operator()(Args... args) const
        { return (*this)[ index(args...) ]; }


        // Indexing with arrays
        template <typename Indices = std::make_index_sequence<ndims> >
        inline constexpr T& operator()(const std::array<indexType, ndims> &indexArray)
        { return arr2seq(indexArray, Indices{}); }

        template <typename Indices = std::make_index_sequence<ndims> >
        inline constexpr T& operator()(const std::array<indexType, ndims> &indexArray) const
        { return arr2seq(indexArray, Indices{}); }


    private:

        template<typename T1>
        std::array<T1, ndims> ConstantArray(const T1 val)
        {
            std::array<T1, ndims> array;
            array.fill(val);
            return array;
        }


        // Column major
        template<class ...Args> requires( layout == arrayLayout::ColMajor )
        inline constexpr indexType index(Args... args)
        {
            // idx = 0;
            // idx = idx * m_dims[ndims - 1] + args[ndims - 1]
            // idx = idx * m_dims[ndims - 2] + args[ndims - 2]
            // idx = idx * m_dims[ndims - 3] + args[ndims - 3]
            //              :
            //              :
            // idx = idx * m_dims[0] + args[0]
            indexType i = ndims-1;
            indexType idx = 0;
            int dummy;
            ( dummy = ... = (idx = idx*m_dims[i--] + args) );  // Trick to evaluate fold expression in reverse
            return idx;
        }


        // Row major
        template<class ...Args> requires( layout == arrayLayout::RowMajor )
        inline constexpr indexType index(Args... args)
        {
            // idx = 0;
            // idx = idx * m_dims[0] + args[0]
            // idx = idx * m_dims[1] + args[1]
            // idx = idx * m_dims[2] + args[2]
            //              :
            //              :
            // idx = idx * m_dims[ndims - 1] + args[ndims - 1]
            indexType i = 0;
            indexType idx = 0;
            ( ... , (idx = idx*m_dims[i++] + args));
            return idx;
        }


        // Implementation for indexing with arrays
        template<typename Array, std::size_t... I>
        inline constexpr T& arr2seq(const Array &a, std::index_sequence<I...>)
        { return (*this)[ index( a[I]... ) ]; }

};


}   // end namespace cnd

#endif  // end VALARRAY_ND