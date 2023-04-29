#ifndef ARRAY_ND
#define ARRAY_ND

#include <vector>
#include <array>
#include <type_traits>
#include <utility>

# include <iostream>


enum class Layout
{
    ColMajor, RowMajor
};

// N dimensions array
template<typename T, int ndims, Layout layout = Layout::ColMajor, typename indexType = std::size_t>
class arrayND
{

    static_assert(ndims >= 1, "Number of dimensions must be greater than zero." );
    static_assert(std::is_integral<indexType>::value, "Index type must be integral");

    private:
        std::array<indexType, ndims> m_dims;
        std::array<indexType, ndims> m_nGhost;
        std::vector<T> m_data;

    public:

        // Constructor
        template<class ...Args> requires (sizeof...(Args) == ndims)
        arrayND(Args... args) 
        {
            indexType i = 0;
            (..., (m_dims[i++] = args));
            m_data.resize( static_cast<indexType>((args * ...)) );
        }

        // Return dimensions
        indexType dimension(const indexType n) const
        { return m_dims[n]; }


        // Total number of elements
        indexType size()
        { return m_data.size(); }


        // Direct pointer access to underlying data
        T* data()
        { return m_data.data(); }


        // Indexing operations
        template<class ...Args> requires (sizeof...(Args) == ndims)
        inline constexpr T& operator()(Args... args)
        { return m_data[ index(args...) ]; }

        template<class ...Args> requires (sizeof...(Args) == ndims)
        inline constexpr T& operator()(Args... args) const
        { return m_data[ index(args...) ]; }


        // Indexing with arrays
        template <typename Indices = std::make_index_sequence<ndims> >
        inline constexpr T& operator()(const std::array<indexType, ndims> &indexArray)
        { return arr2seq(indexArray, Indices{}); }

        template <typename Indices = std::make_index_sequence<ndims> >
        inline constexpr T& operator()(const std::array<indexType, ndims> &indexArray) const
        { return arr2seq(indexArray, Indices{}); }


        // Returns copy with shuffled dimensions
        arrayND shuffle( const std::array<indexType, ndims> &shuffleArray )
        {
            
        }


        // Returns copy with reversed dimensions
        arrayND reverse( const std::array<bool, ndims> &reverseArray )
        {

        }


    private:

        // Column major
        template<class ...Args> requires( layout == Layout::ColMajor )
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
            ( dummy = ... = (idx = idx*m_dims[i--] + args ) );  // Trick to evaluate parameter pack in reverse
            return static_cast<indexType>(idx);
        }

        // Row major
        template<class ...Args> requires( layout == Layout::RowMajor )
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
            ( ... , (idx = idx*m_dims[i++] + args ));
            return static_cast<indexType>(idx);
        }


        // Implementation for indexing with arrays
        template<typename Array, std::size_t... I>
        inline constexpr T& arr2seq(const Array &a, std::index_sequence<I...>)
        { return m_data[ index( a[I]... ) ]; }

};




#endif  // end ARRAY_ND