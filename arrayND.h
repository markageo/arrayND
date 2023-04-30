#ifndef ARRAY_ND
#define ARRAY_ND

#include <vector>
#include <array>
#include <type_traits>
#include <utility>
#include <cstdarg>
#include <numeric>

#include <iostream>


enum class Layout
{
    ColMajor, RowMajor
};

// N dimensional array
template<typename T, int ndims, Layout layout = Layout::ColMajor, typename indexType = long>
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
        template<class ...Args> requires(sizeof...(Args) == ndims)
        arrayND(Args... args) 
        {
            indexType i = 0;
            (..., (m_dims[i++] = args));
            m_data.resize( std::reduce( m_dims.begin(), m_dims.end(), 1, std::multiplies<indexType>() ) );
        }


        template<class ...Args> requires(sizeof...(Args) == ndims)
        arrayND(indexType nGhost, Args... args) 
        {
            std::fill(m_nGhost.begin(), m_nGhost.end(), nGhost);
            indexType i = 0;
            (..., (m_dims[i++] = args + 2*m_nGhost[i]));
            m_data.resize( std::reduce(m_dims.begin(), m_dims.end(), 1, std::multiplies<indexType>() ) );
        }

        // For giving each dimension a different number of ghost points
        arrayND(const std::array<indexType, ndims> &dims, const std::array<indexType, ndims> &nGhost)
        {
            indexType size = 1;
            for (indexType i = 0; i != ndims; i++) {
                m_nGhost[i] = nGhost[i];
                m_dims[i]   = dims[i] + 2*m_nGhost[i];
                size *= m_dims[i];
            }
            m_data.resize( size );
        }


        // Return dimensions excluding ghost cells
        indexType dimension(const indexType n) const
        { return m_dims[n] - 2*m_nGhost[n]; }


        // Return total dimensions i.e. with ghost cells
        indexType gdimension(const indexType n) const
        { return m_dims[n]; }


        // Return number of dimensions
        indexType numDimensions() const
        { return ndims; }


        // Total number of elements
        indexType size()
        { return m_data.size(); }


        // Direct pointer access to underlying data
        T* data()
        { return m_data.data(); }


        // Sets all values (including ghost points) in array to given constant value. Also returns a copy.
        arrayND setConstant(const T value)
        { 
            std::fill( m_data.begin(), m_data.end(), value ); 
            return *this;
        }


        // Sets all values (including ghost points) in array to zero. Also returns a copy.
        arrayND setZero()
        { 
            this->setConstant(0); 
            return *this;
        };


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
        requires(layout == Layout::ColMajor)    // Only column major for now
        {
            arrayND arrayReversed = *this;  // The reversed array
            // indexType stride = 1;
            // indexType nBlocks;
            // indexType nStrides;
            // indexType idxReverse;
            // for (int dim = 0; dim != ndims; dim++) {
                
            //     nStrides = m_dims[dim];
            //     nBlocks = m_data.size() / nStrides;
            //     if (dim > 0) 
            //         stride *= m_dims[dim-1];

            //     if (reverseArray[dim]) {
            //         for (int block = 0; block != nBlocks; block++) {   // Each block
            //             idxReverse = (block + 1)*nStrides - 1;         // Index from the end of the block
            //             for (indexType idx = block; idx != (block + 1)*nStrides; idx += stride) {    // Each element within the block
            //                 arrayReversed.data()[idxReverse] = m_data[idx];
            //                 idxReverse -= stride;
            //             }
            //         }
            //     } 
            // }
            return arrayReversed;
        }


    private:

        template<typename T1>
        std::array<T1, ndims> ConstantArray(const T1 val)
        {
            std::array<T1, ndims> array;
            array.fill(val);
            return array;
        }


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
            ( dummy = ... = (idx = idx*m_dims[i] + args + m_nGhost[i--] ) );  // Trick to evaluate fold expression in reverse
            return idx;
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
            ( ... , (idx = idx*m_dims[i] + args + m_nGhost[i++] ));
            return idx;
        }


        // Implementation for indexing with arrays
        template<typename Array, std::size_t... I>
        inline constexpr T& arr2seq(const Array &a, std::index_sequence<I...>)
        { return m_data[ index( a[I]... ) ]; }

};


#endif  // end ARRAY_ND