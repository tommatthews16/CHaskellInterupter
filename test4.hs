-- A function that operates on a list of (Int, Int) tuples.
processTuples :: [(Int, Int)] -> [Int]
processTuples [] = []
processTuples ((a, b):xs) = (a + b) : processTuples xs

-- A function using pattern matching with wildcards
sumTupleWithWildcards :: (Int, Int, Int) -> Int
sumTupleWithWildcards (a, _, c) = a + c

---- Example usage of both functions
main :: IO ()
main = do
    let tupleList = [(1, 2), (3, 4), (5, 6)]           -- A list of tuples
    let result1 = processTuples tupleList              -- Apply processTuples
    print result1                                      -- Outputs: [3, 7, 11]

    let singleTuple = (10, 20, 30)                     -- A single tuple with 3 elements
    let result2 = sumTupleWithWildcards singleTuple    -- Apply sumTupleWithWildcards
    print result2                                      -- Outputs: 40

    let list = [1..3]
    print list
