namespace AdventOfCode.Data;

public class SparseBigString
{
    public const int PartSize = 1_000_000;

    private readonly long _maxIdxLookup;
    private readonly int _maxLookupLength;
    private readonly int _endKeepAmount;
    private readonly long _startKeepAmount;
    private readonly long _maxPartCount;

    private string[] _parts;
    private Queue<string> _lastParts;
    private string _lastPart = string.Empty;

    private long _partCount = 1;

    public SparseBigString(long maxIdxLookup, int maxLookupLength, int endKeepAmount)
    {
        _maxIdxLookup = maxIdxLookup;
        _maxLookupLength = maxLookupLength;
        _endKeepAmount = endKeepAmount;

        _startKeepAmount = _maxIdxLookup + _maxLookupLength;
        _maxPartCount = (_startKeepAmount / PartSize) + 1;
        _parts = new string[_maxPartCount];
        _lastParts = new Queue<string>(_endKeepAmount);
    }

    public long Length => (_partCount - 1L) * PartSize + _lastPart.Length;
    
    public void Append(string s)
    {
        var availableLength = PartSize - _lastPart.Length;
        if (s.Length <= availableLength)
        {
            _lastPart += s;
        }
        else
        {
            if (_lastParts.Count == _endKeepAmount)
            {
                _ = _lastParts.Dequeue();
            }

            var oldPart = _lastPart + s.Substring(availableLength);
            _lastParts.Enqueue(oldPart);
            _lastPart = s.Substring(availableLength);

            if (_partCount <= _maxPartCount)
            {
                _parts[_partCount - 1] = oldPart;
            }

            _partCount++;
        }
    }

    public void Append(IEnumerable<char> chars) => Append(new string(chars.ToArray()));

    private string GetPart(int pIdx) => pIdx + 1 == _partCount ? _lastPart : _parts[pIdx];

    private string SubstringFromEnd(long partIdx, int pOffset, int length)
    {
        if (partIdx + 1 == _partCount)
        {
            return _lastPart.Substring(pOffset, length);
        }
        
        // subtract 1 to account for _lastPart not in queue 
        var idxFromEnd = (int)(_partCount - partIdx - 1);
        var lastParts = _lastParts.ToList();

        if (pOffset + length < PartSize)
        {
            return lastParts[^idxFromEnd].Substring(pOffset, length);
        }
        
        var l1 = PartSize - pOffset;
        var l2 = length - l1;
        
        var s1 = lastParts[^idxFromEnd].Substring(pOffset, l1);
        return idxFromEnd == 1
            ? s1 + _lastPart.Substring(0, l2)
            : s1 + lastParts[^(idxFromEnd - 1)].Substring(0, l2);
    }

    public string Substring(long startIndex, int length)
    {
        var pIdx = startIndex / PartSize;
        var pOffset = (int) (startIndex % PartSize);
        
        if (startIndex > _maxIdxLookup)
        {
            return SubstringFromEnd(pIdx, pOffset, length);
        }

        if (pOffset + length < PartSize)
        {
            return GetPart((int)pIdx).Substring(pOffset, length);
        }

        var l1 = PartSize - pOffset;
        var l2 =  length - l1;

        return GetPart((int)pIdx).Substring(pOffset, l1) + GetPart((int)pIdx + 1).Substring(0, l2);
    }
}