from fastapi import HTTPException

HTTP_API_KEY_INVALID = HTTPException(
    status_code=403,
    detail="Invalid API Key"
)

HTTP_LIBRARY_NOT_FOUND = lambda e: HTTPException(
    status_code=404,
    detail={"error": "Library not found", "text": str(e)}
)

HTTP_FILE_NOT_FOUND = lambda e: HTTPException(
    status_code=404,
    detail={"error": "File not found", "text": str(e)}
)

