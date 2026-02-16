Memory Management:
    Streaming Approach
    All programs use fgets() to process the dataset one line at a time. This ensures that memory usage is independent of the file size (constant $O(1)$ space for clean, filter, and stats).
    Heap Allocation: neo_top allocates a small array proportional only to the requested $N$ (Top-N), ensuring it can handle billions of records without crashing.
    
    Algorithmic Complexity
    neo_clean & neo_filter: $O(N)$ time complexity, as they perform a single pass over the data.
    neo_stats: $O(N)$ for basic stats. Median computation is $O(N)$ for data ingestion and $O(B \log B)$ for sorting the buffer ($B$ = buffer size).
    neo_top: $O(N \log K)$ where $N$ is the total records and $K$ is the top-N count. This is achieved using a Min-Heap.

    Justification for Buffering (Median)
    Calculating an exact median for an "arbitrarily large" file in one pass is mathematically impossible without storing all elements or using multiple passes. To comply with the "one-pass" and "limited buffering" constraints, 
    Limited Buffer: A fixed-size buffer (MAX_BUFFER) stores the first $10,000$ elements. For smaller datasets, the median is exact.
    Streaming Approximation: For datasets larger than the buffer, the program provides an estimate based on the buffered sample. For production use with massive files, a $P^2$ quantile algorithm or reservoir sampling would be implemented to improve accuracy.